#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "firstdemo/AI/EGuardState.h"
#include "firstdemo/AI/Controllers/GuardAIController.h"
#include "DetectionComponent.generated.h"

class AGuardAIController;
class UBlackboardComponent;
class UInvestigationComponent;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class FIRSTDEMO_API UDetectionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDetectionComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY(EditAnywhere, Category = "Detection|Values")
	float DetectionValue = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Detection|Values")
	float HearingSensedValue = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Detection|Values")
	float DetectionMultiplier = 0.1f;

	UPROPERTY(EditAnywhere, Category = "Detection|Values")
	float UndetectionRate = 0.6f;

	UPROPERTY(EditAnywhere, Category = "Detection|Values")
	float InvestigationTime = 5.0f;

	UPROPERTY(EditAnywhere, Category = "Detection|Values")
	float UpdateRate = 0.5f;

	UPROPERTY(EditAnywhere, Category = "Detection|Hearing")
	float HearingDecayRate = 0.15f;

	UPROPERTY(EditAnywhere, Category = "Detection|Hearing")
	float HearingDecayInterval = 0.5f;

	UPROPERTY(EditAnywhere, Category = "Detection|Hearing")
	float MaxHearingValue = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Detection|Hearing")
	float HearingChaseThreshold = 0.5f;

	UPROPERTY(EditAnywhere, Category = "Detection|Thresholds")
	float MaxDetectionValue = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Detection|Thresholds")
	float SuspiciousThreshold = 0.18f;

	UPROPERTY(EditAnywhere, Category = "Detection|Thresholds")
	float ChaseThreshold = 0.9f;

	UPROPERTY(EditAnywhere, Category = "Detection|Thresholds")
	float ChaseExitThreshold = 0.3f;

	UPROPERTY(EditAnywhere, Category = "Detection|Thresholds")
	float MaxAngleRate = 0.45f;

	UPROPERTY(EditAnywhere, Category = "Detection|Blackboard")
	FName LastLocationKeyName = TEXT("LastLocation");

	UPROPERTY(EditAnywhere, Category = "Detection|Blackboard")
	FName TargetActorKeyName = TEXT("TargetActor");

	UPROPERTY(EditAnywhere, Category = "Detection|Curves")
	TObjectPtr<UCurveFloat> DistanceRateCurve = nullptr;

	UPROPERTY(EditAnywhere, Category = "Detection|Curves")
	TObjectPtr<UCurveFloat> AngleRateCurve = nullptr;

	UPROPERTY(EditAnywhere, Category = "Detection|Curves")
	TObjectPtr<UCurveFloat> HearingDistanceCurve = nullptr;

	UPROPERTY(EditAnywhere, Category = "Detection|Curves")
	TObjectPtr<UCurveFloat> HearingStrengthCurve = nullptr;

	float HearingMultiplier = 0.0f;
	float DetectionRate = 0.0f;
	float DistRate = 0.0f;
	float AngleRate = 0.0f;

	bool bIsHearingSensed = false;
	bool bIsSawSomething = false;
	bool bIsDetecting = false;
	bool bWasInShadow = false;

	FTimerHandle DetectionTimerHandle;
	FTimerHandle UndetectionTimerHandle;
	FTimerHandle InvestigationTimerHandle;
	FTimerHandle RateUpdateHandle;
	FTimerHandle HearingDecayTimerHandle;

	void CalculateDetectionValue();
	void ApplyHearingImpulse(float Impulse);
	void DecayHearingValue();
	void UpdateRates();
	void StartInvestigationTimer(bool bClearSawFlag);
	void CommitTargetLocation(const FVector& Location);
	AActor* ResolveTargetActor();
	UInvestigationComponent* ResolveInvestigationComp() const;

public:
	void StartDetection();
	void StopDetection();
	void HearingSensed(FVector Location, float Strength);
	void InitComp();
	void ResetInvestigationValues();
	float GetDetectionAlpha() const
	{
		const float Sight = ChaseThreshold > 0.0f ? DetectionValue / ChaseThreshold : 0.0f;
		const float Hearing = HearingChaseThreshold > 0.0f ? HearingSensedValue / HearingChaseThreshold : 0.0f;
		return FMath::Clamp(FMath::Max(Sight, Hearing), 0.0f, 1.0f);
	}

private:
	UPROPERTY()
	TObjectPtr<AGuardAIController> GuardController = nullptr;

	UPROPERTY()
	TObjectPtr<UBlackboardComponent> BB = nullptr;

	UPROPERTY()
	TObjectPtr<AActor> TargetActor = nullptr;

	UPROPERTY()
	TObjectPtr<ACharacter> Owner = nullptr;
};