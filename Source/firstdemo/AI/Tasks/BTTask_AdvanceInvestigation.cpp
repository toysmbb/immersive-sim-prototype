#include "BTTask_AdvanceInvestigation.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "firstdemo/AI/Controllers/GuardAIController.h"
#include "firstdemo/AI/Components/InvestigationComponent.h"

UBTTask_AdvanceInvestigation::UBTTask_AdvanceInvestigation()
{
	NodeName = TEXT("Advance Investigation");
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_AdvanceInvestigation, BlackboardKey));
	bCreateNodeInstance = true;
}

EBTNodeResult::Type UBTTask_AdvanceInvestigation::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* AIC = OwnerComp.GetAIOwner();
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!AIC || !BB)
		return EBTNodeResult::Failed;

	AGuardAIController* GuardAIC = Cast<AGuardAIController>(AIC);
	UInvestigationComponent* InvComp = GuardAIC ? GuardAIC->GetInvestigationComp() : AIC->FindComponentByClass<UInvestigationComponent>();
	if (!InvComp)
		return EBTNodeResult::Failed;

	const FName KeyName = GetSelectedBlackboardKey();
	const FVector CurrentPoint = BB->GetValueAsVector(KeyName);
	const bool bContinue = InvComp->AdvanceInvestigation(CurrentPoint);
	BB->ClearValue(KeyName);

	return bContinue ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
}