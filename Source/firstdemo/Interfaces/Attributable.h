#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Attributable.generated.h"

UINTERFACE(BlueprintType)
class FIRSTDEMO_API UAttributable : public UInterface
{
    GENERATED_BODY()
};

class FIRSTDEMO_API IAttributable
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
    void ApplyIncomingDamage(float Damage);
};