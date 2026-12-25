// Fill out your copyright notice in the Description page of Project Settings.


#include "LightSensor.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetRenderingLibrary.h"
#include "Math/Color.h"

// Sets default values
ALightSensor::ALightSensor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ALightSensor::BeginPlay()
{
	Super::BeginPlay();
	
//	GetWorld()->GetTimerManager().SetTimer(CaptureLightTimer, this, &ALightSensor::CaptureLight, CaptureInterval, true);
}

// Called every frame
void ALightSensor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

