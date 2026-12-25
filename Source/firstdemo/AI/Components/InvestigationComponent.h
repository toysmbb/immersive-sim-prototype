#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "firstdemo/AI/EGuardState.h"
#include "InvestigationComponent.generated.h"

class AGuardAIController;
class AGuardCharacter;
class UBlackboardComponent;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class FIRSTDEMO_API UInvestigationComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInvestigationComponent();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, Category = "Investigation")
	int32 MaxSearchPoints = 4;

	UPROPERTY(EditAnywhere, Category = "Investigation")
	float VisitedPointRadius = 250.0f;

	UPROPERTY(EditAnywhere, Category = "Investigation")
	FName LastLocationKeyName = TEXT("LastLocation");

	FVector LastKnownTargetPos = FVector::ZeroVector;
	FVector LastMoveDirection = FVector::ZeroVector;
	TArray<FVector> VisitedSearchPoints;

	TObjectPtr<AGuardAIController> GuardController = nullptr;
	TObjectPtr<UBlackboardComponent> BB = nullptr;
public:
	void ResetSession();
	void ClearVisited();
	void InitComp(AGuardAIController* InController, UBlackboardComponent* InBB);
	void RecordTargetLocation(const FVector& NewLocation);
	void OnGuardStateChanged(EGuardState NewState);
	bool AdvanceInvestigation(const FVector& ReachedPoint);
	void AbortInvestigation();
	const TArray<FVector>& GetVisitedSearchPoints() const { return VisitedSearchPoints; }
	FVector GetLastMoveDirection() const { return LastMoveDirection; }
};