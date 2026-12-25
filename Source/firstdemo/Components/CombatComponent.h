// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "firstdemo/Data/CombatData.h"
#include "CombatComponent.generated.h"


class AActor;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIRSTDEMO_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UCombatComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Data")
	UCombatData* CombatData;
private:
	UPROPERTY(Transient)
	TObjectPtr<AActor> EquippedWeapon = nullptr;

	ACharacter* OwnerCharacter = nullptr;

	void PlayAnimation(UAnimMontage* Animation);
	
	UFUNCTION()
	void OnAnimEnded(UAnimMontage* Montage, bool bInterrupted);

	bool bIsAnimPlaying = false;
public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void InitComp();

	void TryEquipWeapon();

	void UnEquipWeapon();

	UFUNCTION(BlueprintCallable, Category = "Attack")
	void Attack();
};
