// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnvironmentQuery/EnvQueryContext.h"
#include "EnvQueryContext_LastLocation.generated.h"

/**
 * 
 */
UCLASS()
class FIRSTDEMO_API UEnvQueryContext_LastLocation : public UEnvQueryContext
{
	GENERATED_BODY()
public:
	virtual void ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Blackboard")
	FName LastLocationKeyName = TEXT("LastLocation");
};
