#include "EQSTest_Investigation.h"
#include "firstdemo/AI/Controllers/GuardAIController.h"
#include "firstdemo/AI/Characters/GuardCharacter.h"
#include "firstdemo/AI/Components/InvestigationComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "EnvironmentQuery/Items/EnvQueryItemType_VectorBase.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "Engine/World.h"

UEQSTest_Investigation::UEQSTest_Investigation(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	Cost = EEnvTestCost::Medium;
	ValidItemType = UEnvQueryItemType_VectorBase::StaticClass();
	SetWorkOnFloatValues(false);
}

void UEQSTest_Investigation::RunTest(FEnvQueryInstance& QueryInstance) const
{
	UObject* QueryOwner = QueryInstance.Owner.Get();
	AGuardCharacter* GuardCharacter = Cast<AGuardCharacter>(QueryOwner);
	AGuardAIController* GuardAIC = GuardCharacter ? Cast<AGuardAIController>(GuardCharacter->GetController()) : nullptr;
	UBlackboardComponent* BB = GuardAIC ? GuardAIC->GetBB() : nullptr;
	APawn* GuardPawn = GuardAIC ? GuardAIC->GetPawn() : nullptr;
	UInvestigationComponent* InvComp = GuardAIC ? GuardAIC->GetInvestigationComp() : nullptr;
	UWorld* World = GetWorld();

	if (!BB || !GuardPawn || !InvComp || !World)
		return;

	BoolValue.BindData(QueryOwner, QueryInstance.QueryID);
	const bool bExpected = BoolValue.GetValue();

	const FVector LastLocation = BB->GetValueAsVector(LastLocationKeyName);
	FVector ForwardDir = InvComp->GetLastMoveDirection();
	ForwardDir.Z = 0.0f;
	if (!ForwardDir.Normalize())
	{
		ForwardDir = LastLocation - GuardPawn->GetActorLocation();
		ForwardDir.Z = 0.0f;
		if (!ForwardDir.Normalize())
		{
			ForwardDir = GuardPawn->GetActorForwardVector();
			ForwardDir.Z = 0.0f;
			ForwardDir.Normalize();
		}
	}

	const FVector RightDir = FVector::CrossProduct(FVector::UpVector, ForwardDir);
	const TArray<FVector>& VisitedPoints = InvComp->GetVisitedSearchPoints();

	FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(EQS_InvestigationSector), false, GuardPawn);
	if (AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(TEXT("TargetActor"))))
		TraceParams.AddIgnoredActor(TargetActor);

	for (FEnvQueryInstance::ItemIterator It(this, QueryInstance); It; ++It)
	{
		const FVector ItemLoc = GetItemLocation(QueryInstance, It);
		FVector Offset = ItemLoc - LastLocation;
		Offset.Z = 0.0f;

		const float ForwardProj = FVector::DotProduct(Offset, ForwardDir);
		const float SideProj = FVector::DotProduct(Offset, RightDir);
		const float DistSq = Offset.SizeSquared();
		const float EllipseNorm = FMath::Square(ForwardProj / ForwardRadius) + FMath::Square(SideProj / SideRadius);

		bool bAlreadyVisited = false;
		for (const FVector& Visited : VisitedPoints)
		{
			if (FVector::DistSquared2D(ItemLoc, Visited) < FMath::Square(MinDistanceFromVisited)) { bAlreadyVisited = true; break; }
		}

		const FVector TraceStart(LastLocation.X, LastLocation.Y, ItemLoc.Z + 60.0f);
		const bool bBlockedFromOrigin = World->LineTraceTestByChannel(TraceStart, ItemLoc + FVector(0.0f, 0.0f, 60.0f), ECC_Visibility, TraceParams);
		const bool bInSector = !(ForwardProj < 0.0f || DistSq < FMath::Square(MinDistanceFromOrigin) || EllipseNorm > 1.0f || bAlreadyVisited || bBlockedFromOrigin);

		It.SetScore(TestPurpose, FilterType, bInSector, bExpected);
	}
}