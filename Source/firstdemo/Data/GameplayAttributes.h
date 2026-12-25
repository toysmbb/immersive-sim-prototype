#pragma once
#include "CoreMinimal.h"
#include "GameplayAttributes.generated.h"

UENUM(BlueprintType)
enum class EAttributeType : uint8
{
    Health
};

USTRUCT(BlueprintType)
struct FGameplayAttributes
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
    float CurrentValue = 100.0f; 

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes")
    float MaxValue = 100.0f;

    bool ModifyValue(float Amount)
    {
        CurrentValue = FMath::Clamp(CurrentValue + Amount, 0.0f, MaxValue);
        return CurrentValue <= 0.0f;
    }
};