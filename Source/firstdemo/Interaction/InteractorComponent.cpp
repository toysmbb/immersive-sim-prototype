// Fill out your copyright notice in the Description page of Project Settings.


#include "InteractorComponent.h"
#include "InteractableComponent.h"
#include "firstdemo/Player/MainCharacter.h"

// Sets default values for this component's properties
UInteractorComponent::UInteractorComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UInteractorComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UInteractorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UInteractorComponent::TraceInteract(AActor* Interactor)
{
    APlayerController* PC = Cast<APlayerController>(GetOwner()->GetInstigatorController());
    if (!PC)
        return;

    FVector Start;
    FRotator Rotation;
    PC->GetPlayerViewPoint(Start, Rotation);
    FVector End = Start + (Rotation.Vector() * InteractRadius);
    FHitResult HitResult;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(GetOwner());

    FCollisionShape Sphere = FCollisionShape::MakeSphere(50.0f);

    bool bIsHit = GetWorld()->SweepSingleByChannel(HitResult, Start, End, FQuat::Identity, ECollisionChannel::ECC_GameTraceChannel1, Sphere, Params);

    if (bIsHit)
    {
        if (AActor* ItemActor = Cast<AActor>(HitResult.GetActor()))
        {
            if (UInteractableComponent* ItemComp = ItemActor->FindComponentByClass<UInteractableComponent>())
                ItemComp->OnInteractDetected(Interactor);
        }
    }
}

