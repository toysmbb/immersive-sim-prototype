// Fill out your copyright notice in the Description page of Project Settings.


#include "ThrowableItem.h"
#include "firstdemo/Interaction/InteractableComponent.h"
#include "Components/StaticMeshComponent.h"
#include "firstdemo/Player/MainCharacter.h"
#include "Sound/SoundCue.h"
#include "Kismet/GameplayStatics.h"
#include "firstdemo/Systems/NoiseSubsystem.h"

// Sets default values
AThrowableItem::AThrowableItem()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MainMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MainMesh"));
	MainMesh->SetSimulatePhysics(true);
	MainMesh->SetNotifyRigidBodyCollision(true);
	RootComponent = MainMesh;

	InteractableComp = CreateDefaultSubobject<UInteractableComponent>(TEXT("InteractableComp"));
}

// Called when the game starts or when spawned
void AThrowableItem::BeginPlay()
{
	Super::BeginPlay();
	
	InteractableComp->OnInteract.AddDynamic(this, &AThrowableItem::OnInteract);
	MainMesh->OnComponentHit.AddDynamic(this, &AThrowableItem::OnMeshHit);
}

// Called every frame
void AThrowableItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AThrowableItem::TryThrow(FVector Velocity)
{
	if (!bIsAttached || !Char)
		return;

	bIsAttached = false;
	Char->AttachItem(this);
	MainMesh->SetSimulatePhysics(true);
	MainMesh->SetPhysicsLinearVelocity(Velocity * ThrowSpeed);
}

ETeamAttitude::Type AThrowableItem::GetTeamAttitudeTowards(const AActor& Other) const
{
	if (const IGenericTeamAgentInterface* OtherTeamAgent = Cast<IGenericTeamAgentInterface>(&Other))
		return FGenericTeamId::GetAttitude(GetGenericTeamId(), OtherTeamAgent->GetGenericTeamId());

	return ETeamAttitude::Neutral;
}

void AThrowableItem::OnInteract(AActor* Interactor)
{
	Char = Cast<AMainCharacter>(Interactor);
	if (!Char)
		return;

	bIsAttached = !bIsAttached;
	Char->AttachItem(this);
}

void AThrowableItem::OnMeshHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (!bImpactArmed || !DropSound) 
		return;
	
	const float Speed = NormalImpulse.Size() / FMath::Max(MainMesh->GetMass(), 0.01f);
	
	if (Speed < MinImpactSpeed) 
		return;
	
	const float Now = GetWorld()->GetTimeSeconds();
	
	if (Now - LastImpactTime < ImpactCooldown) 
		return;
	
	LastImpactTime = Now;
	
	const float Strength = FMath::GetMappedRangeValueClamped(FVector2D(MinImpactSpeed, MaxImpactSpeed), FVector2D(0.2f, 1.f), Speed);
	
	UGameplayStatics::PlaySoundAtLocation(this, DropSound, Hit.ImpactPoint, Strength, FMath::RandRange(0.9f, 1.1f));
	if (UNoiseSubsystem* NoiseSys = GetWorld()->GetSubsystem<UNoiseSubsystem>()) 
		NoiseSys->MakeNoise(0.5f, Hit.ImpactPoint, this, 2500.f, FName("ItemImpact"));
}

