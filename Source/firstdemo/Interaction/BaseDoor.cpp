// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseDoor.h"
#include "firstdemo/Interaction/InteractableComponent.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "firstdemo/Player/MainCharacter.h"

// Sets default values
ABaseDoor::ABaseDoor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));
	RootComponent = RootComp;

	MainMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MainMesh"));
	MainMesh->SetupAttachment(RootComp);

	InteractableComp = CreateDefaultSubobject<UInteractableComponent>(TEXT("InteractableComp"));
	InteractableComp->OnInteract.AddDynamic(this, &ABaseDoor::OnInteract);
}

// Called when the game starts or when spawned
void ABaseDoor::BeginPlay()
{
	Super::BeginPlay();
	
	InitialRotation = MainMesh->GetRelativeRotation();

	if (CurveFloat)
	{
		FOnTimelineFloat TimeLineProgress;
		TimeLineProgress.BindDynamic(this, &ABaseDoor::OpenDoor);
		TimeLine.AddInterpFloat(CurveFloat, TimeLineProgress);
	}
}

// Called every frame
void ABaseDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TimeLine.TickTimeline(DeltaTime);
}

void ABaseDoor::OnInteract(AActor* Interactor)
{
	AMainCharacter* Char = Cast<AMainCharacter>(Interactor);
	if (!Char)
		return;

	if (!Char->GetKeyTags().Contains(RequiredKey))
		return;

	if(bIsDoorClosed)
		TimeLine.Play();
	else
		TimeLine.Reverse();

	bIsDoorClosed = !bIsDoorClosed;
}

void ABaseDoor::OpenDoor(float Value)
{
	FRotator NewRot = FRotator(InitialRotation.Pitch, InitialRotation.Yaw + DoorRotateAngle * Value,
		InitialRotation.Roll);

	MainMesh->SetRelativeRotation(NewRot);
}

