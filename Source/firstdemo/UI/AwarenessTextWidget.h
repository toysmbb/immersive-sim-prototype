#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AwarenessTextWidget.generated.h"

class UTextBlock;
class UHUDStyleData;

UCLASS()
class FIRSTDEMO_API UAwarenessTextWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float DeltaTime) override;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> StateText = nullptr;

	UPROPERTY(EditAnywhere, Category = "HUD")
	TObjectPtr<UHUDStyleData> Style = nullptr;
};
