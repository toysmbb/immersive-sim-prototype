// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatComponent.h"
#include "GameFramework/Character.h"

// Sets default values for this component's properties
UCombatComponent::UCombatComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


void UCombatComponent::PlayAnimation(UAnimMontage* Animation)
{
	if(bIsAnimPlaying || !OwnerCharacter || !Animation)
		return;

	if (UAnimInstance* AnimInstance = OwnerCharacter->GetMesh()->GetAnimInstance())
	{
		bIsAnimPlaying = true;
		AnimInstance->Montage_Play(Animation, 1.0f);
		FOnMontageEnded MontageEndedDelegate;
		MontageEndedDelegate.BindUObject(this, &UCombatComponent::OnAnimEnded);
		AnimInstance->Montage_SetEndDelegate(MontageEndedDelegate, Animation);

	}
}

void UCombatComponent::OnAnimEnded(UAnimMontage* Montage, bool bInterrupted)
{
	bIsAnimPlaying = false;
}

// Called every frame
void UCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UCombatComponent::InitComp()
{
	OwnerCharacter = Cast<ACharacter>(GetOwner());
	if(!OwnerCharacter)
		return;
}

void UCombatComponent::TryEquipWeapon()
{
	if (!CombatData || !OwnerCharacter || !CombatData->WeaponClass)
		return;

	// A component owns only the weapon spawned for its own character.
	if (IsValid(EquippedWeapon))
		return;

	UWorld* World = OwnerCharacter->GetWorld();
	if (!World)
		return;

	EquippedWeapon = World->SpawnActor<AActor>(CombatData->WeaponClass);
	if (!IsValid(EquippedWeapon))
	{
		EquippedWeapon = nullptr;
		return;
	}

	EquippedWeapon->AttachToComponent(
		OwnerCharacter->GetMesh(),
		FAttachmentTransformRules::SnapToTargetNotIncludingScale,
		CombatData->SocketName);
}

void UCombatComponent::UnEquipWeapon()
{
	if (IsValid(EquippedWeapon))
	{
		EquippedWeapon->Destroy();
	}
	EquippedWeapon = nullptr;
}

void UCombatComponent::Attack()
{
	if (!CombatData)
		return;

	PlayAnimation(CombatData->AttackMontage);
}

