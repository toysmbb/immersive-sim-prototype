#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "LightDetectable.generated.h"

UINTERFACE(BlueprintType)
class FIRSTDEMO_API ULightDetectable : public UInterface
{
    GENERATED_BODY()
};

class FIRSTDEMO_API ILightDetectable
{
    GENERATED_BODY()

public:
	virtual float GetValue() = 0;
};