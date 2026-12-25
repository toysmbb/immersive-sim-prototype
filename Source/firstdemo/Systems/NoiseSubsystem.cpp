// Fill out your copyright notice in the Description page of Project Settings.


#include "NoiseSubsystem.h"
#include "Perception/AISense_Hearing.h"

void UNoiseSubsystem::MakeNoise(float Loudness, FVector Location, AActor* Instigator, float MaxRange, FName Tag)
{
    UWorld* World = GetWorld();
    if (!World)
        return;
    if (Loudness <= 0.0f)
        return;

    UAISense_Hearing::ReportNoiseEvent(World, Location, Loudness, Instigator, MaxRange, Tag);
}
