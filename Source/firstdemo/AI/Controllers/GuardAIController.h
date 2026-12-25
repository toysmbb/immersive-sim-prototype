#pragma once

#include "CoreMinimal.h"
#include "BaseAIController.h"
#include "firstdemo/AI/EGuardState.h"
#include "GuardAIController.generated.h"

class UDetectionComponent;
class UInvestigationComponent;
class UAlertComponent;
class UAlertSubsystem;

UCLASS()
class FIRSTDEMO_API AGuardAIController : public ABaseAIController
{
	GENERATED_BODY()
public:
	AGuardAIController();
protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	UFUNCTION()
	void OnPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	UPROPERTY(EditAnywhere, Category = "DetectionSystem")
	TObjectPtr<UDetectionComponent> DetectionComp = nullptr;

	UPROPERTY(EditAnywhere, Category = "InvestigationSystem")
	TObjectPtr<UInvestigationComponent> InvestigationComp = nullptr;

	UPROPERTY(EditAnywhere, Category = "AlertSystem")
	TObjectPtr<UAlertComponent> AlertComp = nullptr;

	EGuardState GuardState = EGuardState::Patrol;
public:
	EGuardState GetGuardState() const { return GuardState; }
	UFUNCTION(BlueprintCallable, Category = "GuardState")
	void SetGuardState(EGuardState NewState);
	void RequestState(EGuardState NewState);
	UBlackboardComponent* GetBB() const { return BB; }
	UDetectionComponent* GetDetectionComp() const { return DetectionComp; }
	UInvestigationComponent* GetInvestigationComp() const { return InvestigationComp; }
private:
	TObjectPtr<UBlackboardComponent> BB = nullptr;

	void OnGuardStateChanged(EGuardState NewState);
	UAlertSubsystem* AlertSys = nullptr;
	bool bHasBroadcastAlert = false;
};