// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "firstdemo/Interfaces/LightDetectable.h"
#include "Perception/AISightTargetInterface.h"
#include "firstdemo/Interfaces/Attributable.h"
#include "GenericTeamAgentInterface.h"
#include "MainCharacter.generated.h"

class UCameraComponent;
class UInteractorComponent;
class UChildActorComponent;
class UAttributeComponent;
class UCombatComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;
class USoundCue;
class ALightSensor;
class AThrowableItem;

UCLASS()
class FIRSTDEMO_API AMainCharacter : public ACharacter, public ILightDetectable, public IAISightTargetInterface, public IAttributable, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMainCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
private:
	UPROPERTY(EditAnywhere, Category = "Camera")
	UCameraComponent* Camera;
	
	UPROPERTY(EditAnywhere, Category = "Interact")
	UInteractorComponent* InteractComp;

	UPROPERTY(EditAnywhere, Category = "Combat")
	UCombatComponent* CombatComp;

	UPROPERTY(EditAnywhere, Category = "Attributes")
	UAttributeComponent* AttributeComp;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputMappingContext* IMC_Default;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_Move;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_LookYaw;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_LookPitch;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_Jump;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_Crouch;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_Interact;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_Throw;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* IA_Attack;

	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundCue* Footstep;

	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundCue* StopJumpSound = nullptr;
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UChildActorComponent> LightDetectorChild;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Components")
	ALightSensor* LightDetector;
private:
	UPROPERTY(EditAnywhere, Category = "TeamID")
	uint8 TeamID = 2;

	UPROPERTY(EditDefaultsOnly, Category = "Audio")
	float FootStepsInterval = 0.6f;

	FTimerHandle FootStepsTimer;
	FTimerHandle DeathQuitTimer;

	UPROPERTY(EditDefaultsOnly, Category = "Death", meta = (ClampMin = "0.0"))
	float QuitDelay = 0.3f;

	bool bDeathHandled = false;

	UPROPERTY(EditAnywhere)
	USceneComponent* AttachedItemLocation;

	bool bIsJumping = false;
	bool bIsItemAttached = false;

	AThrowableItem* Item = nullptr;
	
	TArray<FName> KeyTags;
public:
	void AddKey(FName KeyTag) { KeyTags.AddUnique(KeyTag); }
	TArray<FName> GetKeyTags() { return KeyTags; }

	void AttachItem(AActor* ItemToAttach);

	UFUNCTION()
	virtual float GetValue() override;

	virtual UAISense_Sight::EVisibilityResult CanBeSeenFrom(const FCanBeSeenFromContext& Context, FVector& OutSeenLocation, int32& OutNumberOfLoSChecksPerformed, 
		int32& OutNumberOfAsyncLosCheckRequested, float& OutSightStrength, int32* UserData, const FOnPendingVisibilityQueryProcessedDelegate* Delegate) override;

	virtual void ApplyIncomingDamage_Implementation(float Damage) override;

	virtual FGenericTeamId GetGenericTeamId() const override { return FGenericTeamId(TeamID); }
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override { TeamID = NewTeamID.GetId(); }
	virtual ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const override;
protected:

	void Move(const FInputActionValue& Value);

	void LookYaw(const FInputActionValue& Value);

	void LookPitch(const FInputActionValue& Value);

	void StartJumping(const FInputActionValue& Value);

	void StopJump(const FInputActionValue& Value);

	void StartCrouch();

	void StopCrouch();

	void TryInteract();

	void PlayFootSteps();

	void StopMove();

	void ThrowItem();

	void TryAttack();

	virtual void Landed(const FHitResult& Hit) override;
protected:
	void OnDeath();
	void QuitGameAfterDeath();

	UFUNCTION()
	void HandleAttributeDepleted(EAttributeType AttributeType);

	virtual void OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;
	virtual void OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;
	void ResetMeshHeight();
};
