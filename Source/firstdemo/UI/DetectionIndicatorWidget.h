#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DetectionIndicatorWidget.generated.h"

class UProgressBar;

UCLASS()
class FIRSTDEMO_API UDetectionIndicatorWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	void UpdateFill(float Alpha, const FLinearColor& Color, float DeltaTime, float FillSpeed);
	void ResetFill();

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> FillBar = nullptr;
};
