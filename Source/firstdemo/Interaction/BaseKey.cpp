// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseKey.h"
#include "firstdemo/Interaction/InteractableComponent.h"
#include "firstdemo/Player/MainCharacter.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ABaseKey::ABaseKey()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MainMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MainMesh"));
	RootComponent = MainMesh;

	InteractableComp = CreateDefaultSubobject<UInteractableComponent>(TEXT("InteractableComp"));
}

// Called when the game starts or when spawned
void ABaseKey::BeginPlay()
{
	Super::BeginPlay();
	
	InteractableComp->OnInteract.AddDynamic(this, &ABaseKey::OnInteract);
}

// Called every frame
void ABaseKey::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABaseKey::OnInteract(AActor* Interactor)
{
	AMainCharacter* Char = Cast<AMainCharacter>(Interactor);
	if (!Char)
		return;

	Char->AddKey(KeyTag);
	this->Destroy();
}

