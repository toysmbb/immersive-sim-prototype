// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GenericTeamAgentInterface.h"
#include "ThrowableItem.generated.h"

class UInteractableComponent;
class UStaticMeshComponent;
class AMainCharacter;

UCLASS()
class FIRSTDEMO_API AThrowableItem : public AActor, public IGenericTeamAgentInterface
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AThrowableItem();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Interact")
	UStaticMeshComponent* MainMesh;

	UPROPERTY(EditAnywhere, Category = "Interact")
	UInteractableComponent* InteractableComp;
	
	UPROPERTY(EditAnywhere, Category = "Projectile")
	float ThrowSpeed = 1000.0f;

	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundCue* DropSound;

	UPROPERTY(EditAnywhere, Category = "TeamID")
	uint8 TeamID = 2;

	bool bIsAttached = false;
	AMainCharacter* Char = nullptr;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual UStaticMeshComponent* GetMesh() const { return MainMesh; }

	virtual USoundCue* GetSound() { return DropSound; }

	virtual void SetAttached(bool isItemAttached) { bIsAttached = isItemAttached; }
	virtual bool IsAttached() const { return bIsAttached; }

	void TryThrow(FVector Velocity);

	virtual FGenericTeamId GetGenericTeamId() const override { return FGenericTeamId(TeamID); }
	virtual void SetGenericTeamId(const FGenericTeamId& NewTeamID) override { TeamID = NewTeamID.GetId(); }
	virtual ETeamAttitude::Type GetTeamAttitudeTowards(const AActor& Other) const override;

	UFUNCTION()
	void OnInteract(AActor* Interactor);

	void SetImpactSoundArmed(bool bArmed) { bImpactArmed = bArmed; }
protected:
	UPROPERTY(EditAnywhere, Category = "Audio")
	float MinImpactSpeed = 150.f;

	UPROPERTY(EditAnywhere, Category = "Audio")
	float MaxImpactSpeed = 800.f;

	UPROPERTY(EditAnywhere, Category = "Audio")
	float ImpactCooldown = 0.25f;

private:
	UFUNCTION()
	void OnMeshHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	bool bImpactArmed = false;
	float LastImpactTime = -100.f;
};
