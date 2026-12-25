// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseKey.generated.h"

class UInteractableComponent;
class UStaticMeshComponent;

UCLASS()
class FIRSTDEMO_API ABaseKey : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseKey();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Mesh")
	UStaticMeshComponent* MainMesh;
	
	UPROPERTY(EditAnywhere, Category = "Interact")
	UInteractableComponent* InteractableComp;

	UFUNCTION()
	virtual void OnInteract(AActor* Interactor);

	UPROPERTY(EditAnywhere, Category = "Tags")
	FName KeyTag;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
