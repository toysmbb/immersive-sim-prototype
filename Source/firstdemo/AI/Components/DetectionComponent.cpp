#include "DetectionComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "firstdemo/AI/Components/InvestigationComponent.h"
#include "firstdemo/Interfaces/LightDetectable.h"

UDetectionComponent::UDetectionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UDetectionComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UDetectionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		FTimerManager& TimerManager = World->GetTimerManager();
		TimerManager.ClearTimer(DetectionTimerHandle);
		TimerManager.ClearTimer(UndetectionTimerHandle);
		TimerManager.ClearTimer(InvestigationTimerHandle);
		TimerManager.ClearTimer(RateUpdateHandle);
		TimerManager.ClearTimer(HearingDecayTimerHandle);
	}
	Super::EndPlay(EndPlayReason);
}

AActor* UDetectionComponent::ResolveTargetActor()
{
	if (!BB)
		return nullptr;

	if (AActor* BBTarget = Cast<AActor>(BB->GetValueAsObject(TargetActorKeyName)))
		TargetActor = BBTarget;

	return TargetActor;
}

UInvestigationComponent* UDetectionComponent::ResolveInvestigationComp() const
{
	if (GuardController && GuardController->GetInvestigationComp())
		return GuardController->GetInvestigationComp();

	if (GuardController)
		return GuardController->FindComponentByClass<UInvestigationComponent>();

	return nullptr;
}

void UDetectionComponent::CommitTargetLocation(const FVector& Location)
{
	if (UInvestigationComponent* InvComp = ResolveInvestigationComp())
		InvComp->RecordTargetLocation(Location);
	else if (BB)
		BB->SetValueAsVector(LastLocationKeyName, Location);
}

void UDetectionComponent::ResetInvestigationValues()
{
	DetectionValue = 0.0f;
	HearingSensedValue = 0.0f;
	bIsSawSomething = false;
	bIsHearingSensed = false;
	if (UWorld* World = GetWorld())
	{
		FTimerManager& TimerManager = World->GetTimerManager();
		TimerManager.ClearTimer(InvestigationTimerHandle);
		TimerManager.ClearTimer(HearingDecayTimerHandle);
	}
}

void UDetectionComponent::StartInvestigationTimer(bool bClearSawFlag)
{
	UWorld* World = GetWorld();
	if (!World || InvestigationTime <= 0.0f)
		return;

	World->GetTimerManager().SetTimer(InvestigationTimerHandle, [this, bClearSawFlag]()
		{
			if (!IsValid(this) || !GuardController)
				return;
			if (bClearSawFlag)
				bIsSawSomething = false;
			if (GuardController->GetGuardState() != EGuardState::Investigate || bIsDetecting)
				return;
			if (DetectionValue > KINDA_SMALL_NUMBER || HearingSensedValue > KINDA_SMALL_NUMBER)
			{
				StartInvestigationTimer(bClearSawFlag);
				return;
			}
			GuardController->SetGuardState(EGuardState::Patrol);
		},
		InvestigationTime,
		false
	);
}

void UDetectionComponent::CalculateDetectionValue()
{
	UWorld* World = GetWorld();
	if (!GuardController || !BB || !World)
		return;

	const float DeltaStep = bIsDetecting ? DetectionMultiplier : -DetectionMultiplier;
	DetectionValue = FMath::Clamp(DetectionValue + DeltaStep, 0.0f, MaxDetectionValue);

	if (DetectionValue >= ChaseThreshold)
	{
		GuardController->RequestState(EGuardState::Chase);
		return;
	}
	if (bIsDetecting && DetectionValue >= SuspiciousThreshold)
	{
		GuardController->RequestState(EGuardState::Suspicious);
		return;
	}

	if (!bIsDetecting)
	{
		const EGuardState CurrentState = GuardController->GetGuardState();
		const bool bLeaveChase = CurrentState == EGuardState::Chase && DetectionValue < ChaseExitThreshold;
		const bool bLeaveSuspicious = CurrentState == EGuardState::Suspicious && DetectionValue < SuspiciousThreshold;
		if (bLeaveChase || bLeaveSuspicious)
		{
			GuardController->SetGuardState(EGuardState::Investigate);
			StartInvestigationTimer(true);
		}
	}

	if (DetectionValue <= 0.0f)
	{
		DetectionValue = 0.0f;
		DetectionRate = 0.0f;
		World->GetTimerManager().ClearTimer(DetectionTimerHandle);
		World->GetTimerManager().ClearTimer(UndetectionTimerHandle);
	}
}

void UDetectionComponent::ApplyHearingImpulse(float Impulse)
{
	UWorld* World = GetWorld();
	if (!GuardController || !World || Impulse <= 0.0f)
		return;

	HearingSensedValue = FMath::Clamp(HearingSensedValue + Impulse, 0.0f, MaxHearingValue);
	if (HearingDecayRate > 0.0f && HearingDecayInterval > 0.0f)
		World->GetTimerManager().SetTimer(HearingDecayTimerHandle, this, &UDetectionComponent::DecayHearingValue, HearingDecayInterval, true);

	if (HearingSensedValue > HearingChaseThreshold)
	{
		GuardController->RequestState(EGuardState::Chase);
		return;
	}

	GuardController->RequestState(EGuardState::Investigate);
	if (GuardController->GetGuardState() == EGuardState::Investigate)
		StartInvestigationTimer(false);
}

void UDetectionComponent::DecayHearingValue()
{
	UWorld* World = GetWorld();
	if (!World)
		return;

	HearingSensedValue = FMath::Max(0.0f, HearingSensedValue - HearingDecayRate);

	if (GuardController && !bIsDetecting && HearingSensedValue <= HearingChaseThreshold && DetectionValue < ChaseExitThreshold && GuardController->GetGuardState() == EGuardState::Chase)
	{
		GuardController->SetGuardState(EGuardState::Investigate);
		StartInvestigationTimer(false);
	}

	if (HearingSensedValue <= 0.0f)
	{
		HearingSensedValue = 0.0f;
		bIsHearingSensed = false;
		World->GetTimerManager().ClearTimer(HearingDecayTimerHandle);
	}
}

void UDetectionComponent::UpdateRates()
{
	UWorld* World = GetWorld();
	AActor* CurrentTarget = ResolveTargetActor();

	if (!bIsDetecting || !Owner || !CurrentTarget || !World)
		return;

	if (!DistanceRateCurve || !AngleRateCurve)
		return;

	bWasInShadow = false;
	bIsSawSomething = true;
	const FVector TargetLocation = CurrentTarget->GetActorLocation();
	const FVector OwnerLocation = Owner->GetActorLocation();
	CommitTargetLocation(TargetLocation);

	FVector Direction = TargetLocation - OwnerLocation;
	Direction.Z = 0.0f;

	const float Distance = FVector::Dist(TargetLocation, OwnerLocation);
	FVector ForwardVector = Owner->GetActorForwardVector();
	ForwardVector.Z = 0.0f;

	const float DotProduct = FVector::DotProduct(ForwardVector.GetSafeNormal(), Direction.GetSafeNormal());
	const float Angle = FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(DotProduct, -1.0f, 1.0f)));

	DistRate = DistanceRateCurve->GetFloatValue(Distance);
	AngleRate = AngleRateCurve->GetFloatValue(Angle);

	if (AngleRate >= MaxAngleRate)
		return;

	DetectionRate = (DistRate + AngleRate) * 0.5f;
	if (DetectionRate <= 0.0f)
		return;

	FTimerManager& TimerManager = World->GetTimerManager();
	const bool bTimerActive = TimerManager.IsTimerActive(DetectionTimerHandle);
	if (!bTimerActive || !FMath::IsNearlyEqual(TimerManager.GetTimerRate(DetectionTimerHandle), DetectionRate, 0.05f))
		TimerManager.SetTimer(DetectionTimerHandle, this, &UDetectionComponent::CalculateDetectionValue, DetectionRate, true);
}

void UDetectionComponent::StartDetection()
{
	UWorld* World = GetWorld();

	if (!World)
		return;

	ResolveTargetActor();

	bIsDetecting = true;
	World->GetTimerManager().ClearTimer(UndetectionTimerHandle);
	World->GetTimerManager().ClearTimer(InvestigationTimerHandle);
	if (UpdateRate > 0.0f)
		World->GetTimerManager().SetTimer(RateUpdateHandle, this, &UDetectionComponent::UpdateRates, UpdateRate, true);
}

void UDetectionComponent::StopDetection()
{
	UWorld* World = GetWorld();
	if (!World)
		return;

	bIsDetecting = false;
	World->GetTimerManager().ClearTimer(DetectionTimerHandle);
	World->GetTimerManager().ClearTimer(RateUpdateHandle);

	if (UndetectionRate > 0.0f && !World->GetTimerManager().IsTimerActive(UndetectionTimerHandle))
		World->GetTimerManager().SetTimer(UndetectionTimerHandle, this, &UDetectionComponent::CalculateDetectionValue, UndetectionRate, true);

	if (GuardController && GuardController->GetGuardState() == EGuardState::Investigate)
		StartInvestigationTimer(true);
}

void UDetectionComponent::HearingSensed(FVector Location, float Strength)
{
	if (!BB || !Owner || !HearingDistanceCurve || !HearingStrengthCurve)
		return;

	ResolveTargetActor();

	bIsHearingSensed = true;
	CommitTargetLocation(Location);

	const FVector OwnerLocation = Owner->GetActorLocation();
	const float Distance = FVector::Dist(Location, OwnerLocation);

	const float DistanceRate = HearingDistanceCurve->GetFloatValue(Distance);
	const float StrengthRate = HearingStrengthCurve->GetFloatValue(Strength);

	HearingMultiplier = DistanceRate + StrengthRate;
	ApplyHearingImpulse(HearingMultiplier);
}

void UDetectionComponent::InitComp()
{
	GuardController = Cast<AGuardAIController>(GetOwner());

	if (!GuardController)
		return;

	BB = GuardController->GetBB();
	if (!BB)
		return;

	Owner = Cast<ACharacter>(GuardController->GetPawn());
}