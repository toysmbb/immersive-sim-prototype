#include "BTTask_AbortInvestigation.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "firstdemo/AI/Controllers/GuardAIController.h"
#include "firstdemo/AI/Components/InvestigationComponent.h"

UBTTask_AbortInvestigation::UBTTask_AbortInvestigation()
{
	NodeName = TEXT("Abort Investigation");
	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTask_AbortInvestigation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AGuardAIController* GuardAIC = Cast<AGuardAIController>(OwnerComp.GetAIOwner());
	if (!GuardAIC)
		return EBTNodeResult::Failed;

	if (UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent())
		BB->ClearValue(TEXT("EQSLocation"));

	if (GuardAIC->GetGuardState() == EGuardState::Investigate)
	{
		if (UInvestigationComponent* InvComp = GuardAIC->GetInvestigationComp())
			InvComp->AbortInvestigation();
	}
	return EBTNodeResult::Succeeded;
}