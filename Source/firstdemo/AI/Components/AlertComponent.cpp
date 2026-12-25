// Fill out your copyright notice in the Description page of Project Settings.


#include "AlertComponent.h"
#include "firstdemo/Systems/AlertSubsystem.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "firstdemo/AI/Controllers/GuardAIController.h"

// Sets default values for this component's properties
UAlertComponent::UAlertComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAlertComponent::BeginPlay()
{
	Super::BeginPlay();

	if (UWorld* World = GetWorld())
	{
		if (UAlertSubsystem* AlertSys = World->GetSubsystem<UAlertSubsystem>())
			AlertSys->OnAlert.AddDynamic(this, &UAlertComponent::OnAlertTriggered);
	}
}

void UAlertComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		if (UAlertSubsystem* AlertSys = World->GetSubsystem<UAlertSubsystem>())
			AlertSys->OnAlert.RemoveDynamic(this, &UAlertComponent::OnAlertTriggered);
	}
	Super::EndPlay(EndPlayReason);
}


// Called every frame
void UAlertComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UAlertComponent::InitComp()
{
	Owner = Cast<AGuardAIController>(GetOwner());
}

void UAlertComponent::OnAlertTriggered(AActor* Source, FVector Location)
{
	if (!Owner)
		return;

	AController* SourceController = Cast<AController>(Source);
	if (Owner == SourceController)
		return;

	if (bIsAlerted)
		return;

	UBlackboardComponent* BB = Owner->GetBB();
	if (!BB)
		return;

	const EGuardState CurrentState = Owner->GetGuardState();
	if (CurrentState == EGuardState::Chase || CurrentState == EGuardState::Suspicious || CurrentState == EGuardState::Alerted)
		return;

	bIsAlerted = true;
	BB->SetValueAsVector(FName("LastLocation"), Location);
	Owner->SetGuardState(EGuardState::Alerted);
}