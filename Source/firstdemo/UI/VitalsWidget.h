#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "firstdemo/Components/AttributeComponent.h"
#include "VitalsWidget.generated.h"

class UProgressBar;
class UVerticalBox;

UCLASS()
class FIRSTDEMO_API UVitalsWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float DeltaTime) override;
	virtual void NativeDestruct() override;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> HealthBar = nullptr;

private:
	UFUNCTION()
	void HandleAttributeChanged(EAttributeType AttributeType, float NewValue, float MaxValue);

	void BindAttributes(UAttributeComponent* NewAttributeComp);
	UProgressBar* CreateBar(UVerticalBox* Box, const FLinearColor& Color);

	TWeakObjectPtr<UAttributeComponent> AttributeComp;
};
