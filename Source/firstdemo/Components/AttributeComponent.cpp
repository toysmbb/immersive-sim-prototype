// Fill out your copyright notice in the Description page of Project Settings.


#include "AttributeComponent.h"

// Sets default values for this component's properties
UAttributeComponent::UAttributeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UAttributeComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...

}

FGameplayAttributes* UAttributeComponent::GetAttributePtr(EAttributeType Type)
{
	switch (Type)
	{
	case EAttributeType::Health:
		return &Health;
		break;
	default:
		return nullptr;
		break;
	}
}

void UAttributeComponent::ModifyAttribute(EAttributeType Type, float Amount)
{
	FGameplayAttributes* TargetAttr = GetAttributePtr(Type);
	if (!TargetAttr) return;

	TargetAttr->ModifyValue(Amount);

	OnAttributeChanged.Broadcast(Type, TargetAttr->CurrentValue, TargetAttr->MaxValue);
	if (TargetAttr->CurrentValue <= 0.0f)
		OnAttributeDepleted.Broadcast(Type);
}

// Called every frame
void UAttributeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (Health.CurrentValue >= 5.0f)
		ModifyAttribute(EAttributeType::Health, HealthRegenRate * DeltaTime);
}

