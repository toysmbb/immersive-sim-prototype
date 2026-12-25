#include "GuardAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "firstdemo/AI/Components/DetectionComponent.h"
#include "firstdemo/AI/Components/InvestigationComponent.h"
#include "firstdemo/AI/Components/AlertComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "firstdemo/AI/Characters/GuardCharacter.h"
#include "firstdemo/Systems/AlertSubsystem.h"
#include "firstdemo/Systems/AwarenessSubsystem.h"

static int32 GetStatePriority(EGuardState State)
{
	switch (State)
	{
	case EGuardState::Patrol:      return 0;
	case EGuardState::Investigate: return 1;
	case EGuardState::Alerted:     return 2;
	case EGuardState::Suspicious:  return 3;
	case EGuardState::Chase:       return 4;
	default:                       return 0;
	}
}

AGuardAIController::AGuardAIController()
{
	DetectionComp = CreateDefaultSubobject<UDetectionComponent>(TEXT("DetectionComp"));
	InvestigationComp = CreateDefaultSubobject<UInvestigationComponent>(TEXT("InvestigationComp"));
	AlertComp = CreateDefaultSubobject<UAlertComponent>(TEXT("AlertComp"));
}

void AGuardAIController::BeginPlay()
{
	Super::BeginPlay();
	if (AIPercepComp)
		AIPercepComp->OnTargetPerceptionUpdated.AddDynamic(this, &AGuardAIController::OnPerceptionUpdated);

	AlertComp->InitComp();

	if (UWorld* World = GetWorld())
	{
		AlertSys = World->GetSubsystem<UAlertSubsystem>();
		if (UAwarenessSubsystem* AwarenessSys = World->GetSubsystem<UAwarenessSubsystem>())
			AwarenessSys->Register(this);
	}
}

void AGuardAIController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		if (UAwarenessSubsystem* AwarenessSys = World->GetSubsystem<UAwarenessSubsystem>())
			AwarenessSys->Unregister(this);
	}
	Super::EndPlay(EndPlayReason);
}

void AGuardAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	BB = GetBlackboardComponent();
	if (!BB)
		return;
	if (InvestigationComp)
		InvestigationComp->InitComp(this, BB);
	if (DetectionComp)
		DetectionComp->InitComp();

	if (const IGenericTeamAgentInterface* TeamAgent = Cast<IGenericTeamAgentInterface>(InPawn))
		SetGenericTeamId(TeamAgent->GetGenericTeamId());
}

void AGuardAIController::OnPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{

	if (!SenseSight)
	{
		UE_LOG(LogTemp, Warning, TEXT("SenseSight is not valid!"));
		return;
	}
	if (!SenseHearing)
	{
		UE_LOG(LogTemp, Warning, TEXT("SenseHearing is not valid!"));
		return;
	}


	FAISenseID SightID = SenseSight->GetSenseID();
	FAISenseID HearingID = SenseHearing->GetSenseID();

	UE_LOG(LogTemp, Warning, TEXT("Percep: %s"), *GetNameSafe(Actor));

	if (Stimulus.WasSuccessfullySensed())
	{
		if (Stimulus.Type == SightID)
		{
			UE_LOG(LogTemp, Warning, TEXT("Seen something!"));
			BB->SetValueAsObject(TEXT("TargetActor"), Actor);
			DetectionComp->StartDetection();
		}
		if (Stimulus.Type == HearingID)
		{
			UE_LOG(LogTemp, Warning, TEXT("Heard something!"));
			BB->SetValueAsObject(TEXT("TargetActor"), Actor);
			DetectionComp->HearingSensed(Stimulus.StimulusLocation, Stimulus.Strength);
		}
	}
	else if (Stimulus.Type == SightID)
		DetectionComp->StopDetection();
}

void AGuardAIController::SetGuardState(EGuardState NewState)
{
	if (!BB)
		return;
	const bool bChanged = (GuardState != NewState);
	GuardState = NewState;
	BB->SetValueAsEnum(TEXT("GuardState"), static_cast<uint8>(GuardState));
	if (bChanged)
		OnGuardStateChanged(NewState);
}

void AGuardAIController::RequestState(EGuardState NewState)
{
	if (GetStatePriority(NewState) >= GetStatePriority(GuardState))
		SetGuardState(NewState);
}

void AGuardAIController::OnGuardStateChanged(EGuardState NewState)
{
	AGuardCharacter* OwnerChar = Cast<AGuardCharacter>(GetPawn());
	if (!OwnerChar)
		return;

	if (NewState != EGuardState::Alerted)
		AlertComp->SetAlerted(false);

	OwnerChar->SetToWalk();

	switch (NewState)
	{
	case EGuardState::Patrol:
		bHasBroadcastAlert = false;
		InvestigationComp->ResetSession();
		break;
	case EGuardState::Chase:
		InvestigationComp->ClearVisited();
		OwnerChar->SetToSprint();
		if (!bHasBroadcastAlert && AlertSys)
		{
			bHasBroadcastAlert = true;
			AlertSys->BroadcastAlert(this, BB->GetValueAsVector(TEXT("LastLocation")));
		}
		break;
	default:
		break;
	}
}