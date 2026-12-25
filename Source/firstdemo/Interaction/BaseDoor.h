// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/TimelineComponent.h"
#include "BaseDoor.generated.h"

class UInteractableComponent;
class UStaticMeshComponent;
class USceneComponent;

UCLASS()
class FIRSTDEMO_API ABaseDoor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseDoor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Root")
	USceneComponent* RootComp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	UStaticMeshComponent* MainMesh;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	UInteractableComponent* InteractableComp;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Door")
	UTimelineComponent* TimeLineComp;

	UPROPERTY(EditAnywhere, Category = "DoorAnimation")
	UCurveFloat* CurveFloat;
		
	FTimeline TimeLine;
	
	UPROPERTY()
	FRotator InitialRotation;

	UPROPERTY(EditAnywhere, Category = "Animation")
	float DoorRotateAngle = 90.0f;

	bool bIsDoorClosed = true;

	UPROPERTY(EditAnywhere, Category = "Lock")
	FName RequiredKey;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
protected:
	UFUNCTION()
	virtual void OnInteract(AActor* Interactor);

	UFUNCTION()
	void OpenDoor(float Value);

};
