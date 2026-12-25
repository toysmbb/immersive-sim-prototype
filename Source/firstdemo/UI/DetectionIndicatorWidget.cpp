#include "DetectionIndicatorWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Overlay.h"
#include "Components/OverlaySlot.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"

TSharedRef<SWidget> UDetectionIndicatorWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		UOverlay* Overlay = WidgetTree->ConstructWidget<UOverlay>();
		WidgetTree->RootWidget = Overlay;

		USizeBox* SizeBox = WidgetTree->ConstructWidget<USizeBox>();
		SizeBox->SetWidthOverride(14.0f);
		SizeBox->SetHeightOverride(46.0f);

		FillBar = WidgetTree->ConstructWidget<UProgressBar>();
		FillBar->SetBarFillType(EProgressBarFillType::BottomToTop);
		FillBar->SetPercent(0.0f);
		SizeBox->AddChild(FillBar);

		UOverlaySlot* OverlaySlot = Overlay->AddChildToOverlay(SizeBox);
		OverlaySlot->SetHorizontalAlignment(HAlign_Center);
		OverlaySlot->SetVerticalAlignment(VAlign_Top);
	}

	return Super::RebuildWidget();
}

void UDetectionIndicatorWidget::UpdateFill(float Alpha, const FLinearColor& Color, float DeltaTime, float FillSpeed)
{
	if (!FillBar)
		return;

	FillBar->SetPercent(FMath::FInterpTo(FillBar->GetPercent(), Alpha, DeltaTime, FillSpeed));
	FillBar->SetFillColorAndOpacity(Color);
}

void UDetectionIndicatorWidget::ResetFill()
{
	if (FillBar)
		FillBar->SetPercent(0.0f);
}
