// Fill out your copyright notice in the Description page of Project Settings.


#include "BTTask_GetPatrolPoint.h"
#include "firstdemo/AI/Characters/GuardCharacter.h"
#include "firstdemo/AI/Controllers/BaseAIController.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_GetPatrolPoint::UBTTask_GetPatrolPoint()
{
	NodeName = TEXT("Get Patrol Points");
    bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTask_GetPatrolPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	ABaseAIController* AIC = Cast<ABaseAIController>(OwnerComp.GetOwner());
	if (!AIC)
		return EBTNodeResult::Failed;

	UBlackboardComponent* BB = Cast<UBlackboardComponent>(AIC->GetBlackboardComponent());
	AGuardCharacter* AI = Cast<AGuardCharacter>(AIC->GetPawn());
	if (!AI || !BB)
		return EBTNodeResult::Failed;

	TArray<AActor*> PatrolPoints = AI->GetPatrolArray();

    if (PatrolPoints.Num() == 0)
        return EBTNodeResult::Failed;

    if (PointIndex >= PatrolPoints.Num() || PointIndex < 0)
        PointIndex = 0;

    if (!IsValid(PatrolPoints[PointIndex]))
        return EBTNodeResult::Failed;

    FVector PointLocation =
        PatrolPoints[PointIndex]->GetActorLocation();

    BB->SetValueAsVector(FName("PatrolLocation"), PointLocation);

    PointIndex++;

    return EBTNodeResult::Succeeded;
}
