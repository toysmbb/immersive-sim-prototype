// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "NoiseSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class FIRSTDEMO_API UNoiseSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable, Category = "Noise")
	void MakeNoise(float Loudness, FVector Location, AActor* Instigator, float MaxRange, FName Tag);
};
