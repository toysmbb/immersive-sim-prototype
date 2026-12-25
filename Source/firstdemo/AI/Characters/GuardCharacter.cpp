// Fill out your copyright notice in the Description page of Project Settings.


#include "GuardCharacter.h"
#include "firstdemo/Components/CombatComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "firstdemo/Components/AttributeComponent.h"

// Sets default values
AGuardCharacter::AGuardCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CombatComp = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComp"));

	AttributeComp = CreateDefaultSubobject<UAttributeComponent>(TEXT("AttributeComp"));
}

// Called when the game starts or when spawned
void AGuardCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	CombatComp->InitComp();
	CombatComp->TryEquipWeapon();

	AttributeComp->OnAttributeChanged.AddDynamic(this, &AGuardCharacter::HandleAttributeChanged);
	AttributeComp->OnAttributeDepleted.AddDynamic(this, &AGuardCharacter::HandleAttributeDepleted);
}

// Called every frame
void AGuardCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AGuardCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AGuardCharacter::SetToWalk()
{
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AGuardCharacter::SetToSprint()
{
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

ETeamAttitude::Type AGuardCharacter::GetTeamAttitudeTowards(const AActor& Other) const
{
	if (const IGenericTeamAgentInterface* OtherTeamAgent = Cast<IGenericTeamAgentInterface>(&Other))
		return FGenericTeamId::GetAttitude(GetGenericTeamId(), OtherTeamAgent->GetGenericTeamId());

	return ETeamAttitude::Neutral;
}

void AGuardCharacter::ApplyIncomingDamage_Implementation(float Damage)
{
	AttributeComp->ModifyAttribute(EAttributeType::Health, -Damage);
}

void AGuardCharacter::OnDeath()
{
	if (CombatComp)
		CombatComp->UnEquipWeapon();

	Destroy();
}

void AGuardCharacter::HandleAttributeDepleted(EAttributeType AttributeType)
{
	if (AttributeType == EAttributeType::Health)
		OnDeath();
}

void AGuardCharacter::HandleAttributeChanged(EAttributeType AttributeType, float NewValue, float MaxValue)
{

}
