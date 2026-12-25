// Fill out your copyright notice in the Description page of Project Settings.


#include "MainCharacter.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "firstdemo/Interaction/InteractorComponent.h"
#include "Sound/SoundCue.h"
#include "Kismet/GameplayStatics.h"
#include "firstdemo/Systems/NoiseSubsystem.h"
#include "firstdemo/Interaction/ThrowableItem.h"
#include "Components/ChildActorComponent.h"
#include "firstdemo/Components/CombatComponent.h"
#include "firstdemo/Components/AttributeComponent.h"
#include "firstdemo/AI/Characters/LightSensor.h"
#include "TimerManager.h"
#include "Kismet/KismetSystemLibrary.h"

// Sets default values
AMainCharacter::AMainCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(GetCapsuleComponent());
	Camera->bUsePawnControlRotation = true;
	bUseControllerRotationPitch = true;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;
	GetCharacterMovement()->bOrientRotationToMovement = false;

	InteractComp = CreateDefaultSubobject<UInteractorComponent>(TEXT("InteractComp"));

	AttachedItemLocation = CreateDefaultSubobject<USceneComponent>(TEXT("AttachedItemLocation"));
	AttachedItemLocation->SetupAttachment(Camera);

	LightDetectorChild = CreateDefaultSubobject<UChildActorComponent>(TEXT("LightDetectorChildActor"));
	LightDetectorChild->SetupAttachment(GetRootComponent());

	CombatComp = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComp"));

	AttributeComp = CreateDefaultSubobject<UAttributeComponent>(TEXT("AttributeComp"));
}

// Called when the game starts or when spawned
void AMainCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* SubSystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
			SubSystem->AddMappingContext(IMC_Default, 0);
	}

	AttributeComp->OnAttributeDepleted.AddDynamic(this, &AMainCharacter::HandleAttributeDepleted);

   LightDetector = Cast<ALightSensor>(LightDetectorChild->GetChildActor());
   CombatComp->InitComp();
   CombatComp->TryEquipWeapon();
}

// Called to bind functionality to input
void AMainCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);      
	
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AMainCharacter::Move);
		EIC->BindAction(IA_Move, ETriggerEvent::Completed, this, &AMainCharacter::StopMove);
		EIC->BindAction(IA_LookYaw, ETriggerEvent::Triggered, this, &AMainCharacter::LookYaw);
		EIC->BindAction(IA_LookPitch, ETriggerEvent::Triggered, this, &AMainCharacter::LookPitch);
		EIC->BindAction(IA_Jump, ETriggerEvent::Started, this, &AMainCharacter::StartJumping);
		EIC->BindAction(IA_Jump, ETriggerEvent::Completed, this, &AMainCharacter::StopJump);
		EIC->BindAction(IA_Crouch, ETriggerEvent::Started, this, &AMainCharacter::StartCrouch);
		EIC->BindAction(IA_Crouch, ETriggerEvent::Completed, this, &AMainCharacter::StopCrouch);
		EIC->BindAction(IA_Interact, ETriggerEvent::Started, this, &AMainCharacter::TryInteract);
		EIC->BindAction(IA_Throw, ETriggerEvent::Started, this, &AMainCharacter::ThrowItem);
		EIC->BindAction(IA_Attack, ETriggerEvent::Started, this, &AMainCharacter::TryAttack);
	}
}

void AMainCharacter::AttachItem(AActor* ItemToAttach)
{
	if (!ItemToAttach)
			return;

	Item = Cast<AThrowableItem>(ItemToAttach);
	if (!Item)
		return;

	if (Item->IsAttached())
	{
		bIsItemAttached = true;
		CombatComp->UnEquipWeapon();
		Item->SetImpactSoundArmed(false);
		Item->GetMesh()->SetSimulatePhysics(false);
		Item->AttachToComponent(AttachedItemLocation, FAttachmentTransformRules::SnapToTargetNotIncludingScale, NAME_None);
	}
	else
	{
		bIsItemAttached = false;
		CombatComp->TryEquipWeapon();
		Item->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
		Item->GetMesh()->SetSimulatePhysics(true);
		Item->SetImpactSoundArmed(true);
	}
}

float AMainCharacter::GetValue()
{
	return LightDetector ? LightDetector->GetLightDetectionValue() : 0.0f;
}

UAISense_Sight::EVisibilityResult AMainCharacter::CanBeSeenFrom(const FCanBeSeenFromContext& Context, FVector& OutSeenLocation, int32& OutNumberOfLoSChecksPerformed, int32& OutNumberOfAsyncLosCheckRequested, float& OutSightStrength, int32* UserData, const FOnPendingVisibilityQueryProcessedDelegate* Delegate)
{
	OutNumberOfLoSChecksPerformed = 0;
	OutNumberOfAsyncLosCheckRequested = 0;
	OutSightStrength = 0.0f;
	
	UWorld* World = GetWorld();
	if (!World || GetValue() <= 0.1f && bIsCrouched)
		return UAISense_Sight::EVisibilityResult::NotVisible;

	TArray<AActor*> AttachedActors;
	GetAttachedActors(AttachedActors, true, true);

	FCollisionQueryParams Params(SCENE_QUERY_STAT(AISight), false, this);
	Params.AddIgnoredActors(AttachedActors);
	if (Context.IgnoreActor)
		Params.AddIgnoredActor(Context.IgnoreActor);

	const FVector TargetPoints[] = { GetActorLocation(), GetPawnViewLocation() };
	for (const FVector& Point : TargetPoints)
	{
		FHitResult Hit;
		OutNumberOfLoSChecksPerformed++;
		if (!World->LineTraceSingleByChannel(Hit, Context.ObserverLocation, Point, ECC_Visibility, Params))
		{
			OutSeenLocation = Point;
			OutSightStrength = 1.0f;
			return UAISense_Sight::EVisibilityResult::Visible;
		}
	}

	return UAISense_Sight::EVisibilityResult::NotVisible;
}

void AMainCharacter::ApplyIncomingDamage_Implementation(float Damage)
{
	AttributeComp->ModifyAttribute(EAttributeType::Health, -Damage);
}

ETeamAttitude::Type AMainCharacter::GetTeamAttitudeTowards(const AActor& Other) const
{
	if (const IGenericTeamAgentInterface* OtherTeamAgent = Cast<IGenericTeamAgentInterface>(&Other))
		return FGenericTeamId::GetAttitude(GetGenericTeamId(), OtherTeamAgent->GetGenericTeamId());

	return ETeamAttitude::Neutral;
}

void AMainCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();
	if (MovementVector.X != 0.f)
		AddMovementInput(GetActorForwardVector(), MovementVector.X);
	if (MovementVector.Y != 0.f)
		AddMovementInput(GetActorRightVector(), MovementVector.Y);

	if ((MovementVector.X != 0.0f || MovementVector.Y != 0.0f) || !bIsCrouched || bIsJumping)
	{
		if (!GetWorldTimerManager().IsTimerActive(FootStepsTimer))
		{
			PlayFootSteps();
			GetWorldTimerManager().SetTimer(FootStepsTimer, this, &AMainCharacter::PlayFootSteps, FootStepsInterval, true);
		}
	}
}

void AMainCharacter::LookYaw(const FInputActionValue& Value)
{
	AddControllerYawInput(Value.Get<float>());
}

void AMainCharacter::LookPitch(const FInputActionValue& Value)
{
	AddControllerPitchInput(Value.Get<float>());
}

void AMainCharacter::StartJumping(const FInputActionValue& Value)
{
	bIsJumping = true;
	Jump();
}

void AMainCharacter::StopJump(const FInputActionValue& Value)
{
	StopJumping();
}

void AMainCharacter::StartCrouch()
{
	Crouch();
	GetWorldTimerManager().ClearTimer(FootStepsTimer);
}

void AMainCharacter::StopCrouch()
{
	UnCrouch();
}

void AMainCharacter::TryInteract()
{
	InteractComp->TraceInteract(this);
}
	
void AMainCharacter::PlayFootSteps()
{
	if(bIsCrouched || bIsJumping)
		return;

	UGameplayStatics::PlaySound2D(GetWorld(), Footstep);
	if (UWorld* World = GetWorld())
	{
		if (UNoiseSubsystem* NoiseSys = World->GetSubsystem<UNoiseSubsystem>())
			NoiseSys->MakeNoise(0.5f, GetActorLocation(), this, 1500.0f, FName("Footsteps"));
	}
}

void AMainCharacter::StopMove()
{
	GetWorldTimerManager().ClearTimer(FootStepsTimer);
}

void AMainCharacter::ThrowItem()
{
	if(!Item)
		return;

	Item->TryThrow(GetControlRotation().Vector());
}

void AMainCharacter::TryAttack()
{
	if (CombatComp)
		CombatComp->Attack();
}

void AMainCharacter::Landed(const FHitResult& Hit)
{
	Super::Landed(Hit);

	bIsJumping = false;

	if (StopJumpSound)
		UGameplayStatics::PlaySound2D(this, StopJumpSound);

	if (UWorld* World = GetWorld())
	{
		if (UNoiseSubsystem* NoiseSys = World->GetSubsystem<UNoiseSubsystem>())
			NoiseSys->MakeNoise(0.5f, GetActorLocation(), this, 1700.0f, FName("Jump"));
	}
}

void AMainCharacter::OnDeath()
{
	if (bDeathHandled)
		return;

	bDeathHandled = true;
	GetWorldTimerManager().ClearTimer(FootStepsTimer);
	DisableInput(Cast<APlayerController>(GetController()));
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	if (QuitDelay <= 0.0f)
	{
		QuitGameAfterDeath();
		return;
	}

	GetWorldTimerManager().SetTimer(DeathQuitTimer, this, &AMainCharacter::QuitGameAfterDeath, QuitDelay, false);
}

void AMainCharacter::QuitGameAfterDeath()
{
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
		UKismetSystemLibrary::QuitGame(this, PC, EQuitPreference::Quit, false);
}

void AMainCharacter::HandleAttributeDepleted(EAttributeType AttributeType)
{
	if (AttributeType == EAttributeType::Health)
		OnDeath();
}

void AMainCharacter::OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	Super::OnStartCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
	ResetMeshHeight();
}

void AMainCharacter::OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust)
{
	Super::OnEndCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
	ResetMeshHeight();
}

void AMainCharacter::ResetMeshHeight()
{
	const ACharacter* DefaultCharacter = GetClass()->GetDefaultObject<ACharacter>();
	FVector MeshLocation = GetMesh()->GetRelativeLocation();
	MeshLocation.Z = DefaultCharacter->GetMesh()->GetRelativeLocation().Z;
	GetMesh()->SetRelativeLocation(MeshLocation);
}