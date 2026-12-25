// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightSensor.generated.h"

class USceneCaptureComponent2D;
class UStaticMeshComponent;
class USpringArmComponent;
class UTextureRenderTarget2D;

UCLASS()
class FIRSTDEMO_API ALightSensor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALightSensor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Light Sensor")
	float LightDetectionValue = 0.0f;
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	float GetLightDetectionValue() const { return LightDetectionValue; }
};
