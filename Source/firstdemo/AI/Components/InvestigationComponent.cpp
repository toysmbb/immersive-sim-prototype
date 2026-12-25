#include "InvestigationComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "firstdemo/AI/Controllers/GuardAIController.h"
#include "firstdemo/AI/Components/DetectionComponent.h"

UInvestigationComponent::UInvestigationComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UInvestigationComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UInvestigationComponent::InitComp(AGuardAIController* InController, UBlackboardComponent* InBB)
{
	GuardController = InController;
	BB = InBB;
}

void UInvestigationComponent::RecordTargetLocation(const FVector& NewLocation)
{
	if (!BB)
		return;
	
	if (!LastKnownTargetPos.IsNearlyZero())
	{
		FVector Delta = NewLocation - LastKnownTargetPos;
		Delta.Z = 0.0f;
		if (Delta.SizeSquared() > FMath::Square(15.0f)) 
			LastMoveDirection = Delta.GetSafeNormal();
	}
	LastKnownTargetPos = NewLocation;
	BB->SetValueAsVector(LastLocationKeyName, NewLocation);
}

void UInvestigationComponent::ClearVisited()
{
	VisitedSearchPoints.Empty();
}

void UInvestigationComponent::ResetSession()
{
	ClearVisited();
	LastMoveDirection = FVector::ZeroVector;
	LastKnownTargetPos = FVector::ZeroVector;
}



bool UInvestigationComponent::AdvanceInvestigation(const FVector& ReachedPoint)
{
	if (!GuardController) 
		return false;
	
	if (!ReachedPoint.IsNearlyZero())
	{
		bool bExists = false;
		for (const FVector& Pt : VisitedSearchPoints)
		{
			if (FVector::DistSquared2D(Pt, ReachedPoint) < FMath::Square(VisitedPointRadius))
			{
				bExists = true;
				break;
			}
		}
		if (!bExists) 
			VisitedSearchPoints.Add(ReachedPoint);
	}
	if (VisitedSearchPoints.Num() >= MaxSearchPoints)
	{
		AbortInvestigation();
		return false;
	}
	return true;
}

void UInvestigationComponent::AbortInvestigation()
{
	if (!GuardController)
		return;
	
	ResetSession();
	
	if (UDetectionComponent* DetComp = GuardController->GetDetectionComp()) 
		DetComp->ResetInvestigationValues();
	
	GuardController->SetGuardState(EGuardState::Patrol);
}