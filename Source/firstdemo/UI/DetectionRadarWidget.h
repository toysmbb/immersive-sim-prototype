#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DetectionRadarWidget.generated.h"

class AGuardAIController;
class UCanvasPanel;
class UHUDStyleData;
class UDetectionIndicatorWidget;

UCLASS()
class FIRSTDEMO_API UDetectionRadarWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UDetectionRadarWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float DeltaTime) override;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCanvasPanel> Root = nullptr;

	UPROPERTY(EditAnywhere, Category = "HUD")
	TObjectPtr<UHUDStyleData> Style = nullptr;

	UPROPERTY(EditAnywhere, Category = "HUD")
	TSubclassOf<UDetectionIndicatorWidget> IndicatorClass;

private:
	UDetectionIndicatorWidget* CreateIndicator(const FVector2D& Size);
	void RemoveStaleIndicators();

	UPROPERTY()
	TMap<TWeakObjectPtr<AGuardAIController>, TObjectPtr<UDetectionIndicatorWidget>> Indicators;
};
