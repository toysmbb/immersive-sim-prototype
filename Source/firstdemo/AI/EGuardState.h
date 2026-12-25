#pragma once
#include "CoreMinimal.h"
#include "EGuardState.generated.h"

UENUM(BlueprintType)
enum class EGuardState : uint8
{
	Patrol UMETA(DisplayName = "Patrol"),
	Suspicious UMETA(DisplayName = "Suspicious"),
	Investigate UMETA(DisplayName = "Investigate"),
	Chase UMETA(DisplayName = "Chase"),
	Combat UMETA(DisplayName = "Combat"),
	Alerted UMETA(DisplayName = "Alerted")
};