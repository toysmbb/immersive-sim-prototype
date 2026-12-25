// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "firstdemo/Data/GameplayAttributes.h"
#include "AttributeComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, EAttributeType, AttributeType, float, NewValue, float, MaxValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAttributeDepleted, EAttributeType, AttributeType);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class FIRSTDEMO_API UAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UAttributeComponent();

	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UPROPERTY()
	FOnAttributeChanged OnAttributeChanged;

	UPROPERTY()
	FOnAttributeDepleted OnAttributeDepleted;
protected:
	// Called when the game starts
	virtual void BeginPlay() override;
private:
	UPROPERTY(EditAnywhere, Category = "Attributes")
	FGameplayAttributes Health;

	UPROPERTY(EditAnywhere, Category = "Regeneration", meta = (ClampMin = "0.0"))
	float HealthRegenRate = 0.0f;
public:
	FGameplayAttributes* GetAttributePtr(EAttributeType Type);
	void ModifyAttribute(EAttributeType Type, float Amount);
};
