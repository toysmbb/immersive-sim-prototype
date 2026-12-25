// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GenericTeamAgentInterface.h"
#include "firstdemo/Interfaces/Attributable.h"
#include "GuardCharacter.generated.h"

class UCombatComponent;
class UAttributeComponent;

UCLASS()
class FIRSTDEMO_API AGuardCharacter : public ACharacter, public IGenericTeamAgentInterface, public IAttributable
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AGuardCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Patrol")
	TArray<TObjectPtr<AActor>> PatrolPoints;

	UPROPERTY(EditAnywhere, Category = "Combat")
	UCombatComponent* CombatComp;

	UPROPERTY(EditAnywhere, Category = "Attributes")
	UAttributeComponent* AttributeComp;

	UPROPERTY(EditAnywhere, Category = "Speed")
	float WalkSpeed = 250.0f;

	UPROPERTY(EditAnywhere, Category = "Speed")
	float SprintSpeed = 550.0f;

	UPROPERTY(EditAnywhere, Category = "TeamID")
	uint8 TeamID = 1;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	TArray<TObjectPtr<AActor>> GetPatrolArray() const { return PatrolPoints; }

	void SetToWalk();
	void SetToSprint();
	virtual FGenericTeamId GetGenericTeamId() const override { return FGenericTeamId(TeamID); }
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override { TeamID = NewTeamID.GetId(); }
	virtual ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const override;
	virtual void ApplyIncomingDamage_Implementation(float Damage) override;
protected:
	void OnDeath();

	UFUNCTION()
	void HandleAttributeDepleted(EAttributeType AttributeType);
	UFUNCTION()
	void HandleAttributeChanged(EAttributeType AttributeType, float NewValue, float MaxValue);
};
