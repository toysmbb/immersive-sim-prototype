#include "EnvQueryContext_LastLocation.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_Point.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "firstdemo/AI/Characters/GuardCharacter.h"
#include "firstdemo/AI/Controllers/GuardAIController.h"

void UEnvQueryContext_LastLocation::ProvideContext(FEnvQueryInstance& QueryInstance, FEnvQueryContextData& ContextData) const
{
	AGuardCharacter* GuardCharacter = Cast<AGuardCharacter>(QueryInstance.Owner.Get());
	AGuardAIController* GuardAIC = GuardCharacter ? Cast<AGuardAIController>(GuardCharacter->GetController()) : nullptr;
	UBlackboardComponent* BB = GuardAIC ? GuardAIC->GetBB() : nullptr;
	if (!BB)
		return;

	const FVector Location = BB->GetValueAsVector(LastLocationKeyName);
	UEnvQueryItemType_Point::SetContextHelper(ContextData, Location);
}