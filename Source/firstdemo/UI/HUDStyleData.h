#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameFramework/Pawn.h"
#include "firstdemo/AI/EGuardState.h"
#include "HUDStyleData.generated.h"

USTRUCT(BlueprintType)
struct FAwarenessStyle
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "Awareness")
	FText Text;

	UPROPERTY(EditAnywhere, Category = "Awareness")
	FLinearColor Color = FLinearColor::White;

	UPROPERTY(EditAnywhere, Category = "Awareness")
	int32 Priority = 0;
};

UCLASS()
class FIRSTDEMO_API UHUDStyleData : public UDataAsset
{
	GENERATED_BODY()
public:
	UHUDStyleData();

	UPROPERTY(EditAnywhere, Category = "Awareness")
	TMap<EGuardState, FAwarenessStyle> States;

	UPROPERTY(EditAnywhere, Category = "Awareness", meta = (ClampMin = "0.0"))
	float MaxShowDistance = 2000.0f;

	UPROPERTY(EditAnywhere, Category = "Detection")
	FLinearColor DefaultDetectionColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, Category = "Detection", meta = (ClampMin = "0.0"))
	float FillSpeed = 8.0f;

	UPROPERTY(EditAnywhere, Category = "Detection")
	FVector2D IndicatorSize = FVector2D(160.0f, 400.0f);

	bool IsInRange(const APawn* Player, const APawn* Guard) const;

private:
	void AddState(EGuardState State, const TCHAR* Text, const FLinearColor& Color, int32 Priority);
};
