#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "AwarenessSubsystem.generated.h"

class AGuardAIController;

UCLASS()
class FIRSTDEMO_API UAwarenessSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
public:
	void Register(AGuardAIController* Guard) { Guards.AddUnique(Guard); }
	void Unregister(AGuardAIController* Guard) { Guards.Remove(Guard); }
	const TArray<TWeakObjectPtr<AGuardAIController>>& GetGuards() const { return Guards; }
private:
	TArray<TWeakObjectPtr<AGuardAIController>> Guards;
};
