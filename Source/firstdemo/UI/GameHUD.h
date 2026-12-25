#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "GameHUD.generated.h"

class UUserWidget;

UCLASS()
class FIRSTDEMO_API AGameHUD : public AHUD
{
	GENERATED_BODY()
public:
	AGameHUD();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TArray<TSubclassOf<UUserWidget>> Widgets;
};
