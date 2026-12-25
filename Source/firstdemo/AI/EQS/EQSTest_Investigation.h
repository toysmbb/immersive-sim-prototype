#pragma once

#include "CoreMinimal.h"
#include "EnvironmentQuery/EnvQueryTest.h"
#include "EQSTest_Investigation.generated.h"

UCLASS()
class FIRSTDEMO_API UEQSTest_Investigation : public UEnvQueryTest
{
	GENERATED_BODY()

public:
	UEQSTest_Investigation(const FObjectInitializer& ObjectInitializer);
	virtual void RunTest(FEnvQueryInstance& QueryInstance) const override;

protected:
	UPROPERTY(EditDefaultsOnly, Category = "Investigation")
	float ForwardRadius = 1100.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Investigation")
	float SideRadius = 700.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Investigation")
	float MinDistanceFromOrigin = 200.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Investigation")
	float MinDistanceFromVisited = 280.0f;

	UPROPERTY(EditDefaultsOnly, Category = "Investigation")
	FName LastLocationKeyName = TEXT("LastLocation");
};