// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CombatData.generated.h"

class UAnimMontage;

UCLASS()
class FIRSTDEMO_API UCombatData : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<AActor> WeaponClass;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	FName SocketName;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	bool bIsWeaponEquipped;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	UAnimMontage* AttackMontage;
};
