// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AlertSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAlert, AActor*, Source, FVector, Location);

UCLASS()
class FIRSTDEMO_API UAlertSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY()
	FOnAlert OnAlert;

	void BroadcastAlert(AActor* Source, FVector Location)
	{
		OnAlert.Broadcast(Source, Location);
	}
};
