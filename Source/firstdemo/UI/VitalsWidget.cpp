#include "VitalsWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"

TSharedRef<SWidget> UVitalsWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>();
		WidgetTree->RootWidget = Canvas;

		UVerticalBox* Box = WidgetTree->ConstructWidget<UVerticalBox>();
		UCanvasPanelSlot* CanvasSlot = Canvas->AddChildToCanvas(Box);
		CanvasSlot->SetAnchors(FAnchors(0.0f, 1.0f));
		CanvasSlot->SetAlignment(FVector2D(0.0f, 1.0f));
		CanvasSlot->SetPosition(FVector2D(40.0f, -40.0f));
		CanvasSlot->SetAutoSize(true);

		HealthBar = CreateBar(Box, FLinearColor(0.8f, 0.05f, 0.05f));
	}

	return Super::RebuildWidget();
}

UProgressBar* UVitalsWidget::CreateBar(UVerticalBox* Box, const FLinearColor& Color)
{
	USizeBox* SizeBox = WidgetTree->ConstructWidget<USizeBox>();
	SizeBox->SetWidthOverride(300.0f);
	SizeBox->SetHeightOverride(18.0f);

	UProgressBar* Bar = WidgetTree->ConstructWidget<UProgressBar>();
	Bar->SetFillColorAndOpacity(Color);
	SizeBox->AddChild(Bar);

	UVerticalBoxSlot* BoxSlot = Box->AddChildToVerticalBox(SizeBox);
	BoxSlot->SetPadding(FMargin(0.0f, 4.0f));

	return Bar;
}

void UVitalsWidget::NativeTick(const FGeometry& MyGeometry, float DeltaTime)
{
	Super::NativeTick(MyGeometry, DeltaTime);

	APawn* Pawn = GetOwningPlayerPawn();
	UAttributeComponent* CurrentComp = Pawn ? Pawn->FindComponentByClass<UAttributeComponent>() : nullptr;
	if (CurrentComp != AttributeComp.Get())
		BindAttributes(CurrentComp);
}

void UVitalsWidget::NativeDestruct()
{
	BindAttributes(nullptr);
	Super::NativeDestruct();
}

void UVitalsWidget::BindAttributes(UAttributeComponent* NewAttributeComp)
{
	if (AttributeComp.IsValid())
		AttributeComp->OnAttributeChanged.RemoveDynamic(this, &UVitalsWidget::HandleAttributeChanged);

	AttributeComp = NewAttributeComp;
	if (!NewAttributeComp)
		return;

	NewAttributeComp->OnAttributeChanged.AddUniqueDynamic(this, &UVitalsWidget::HandleAttributeChanged);

	if (const FGameplayAttributes* Attribute = NewAttributeComp->GetAttributePtr(EAttributeType::Health))
		HandleAttributeChanged(EAttributeType::Health, Attribute->CurrentValue, Attribute->MaxValue);
}

void UVitalsWidget::HandleAttributeChanged(EAttributeType AttributeType, float NewValue, float MaxValue)
{
	if (AttributeType == EAttributeType::Health && HealthBar)
		HealthBar->SetPercent(MaxValue > 0.0f ? NewValue / MaxValue : 0.0f);
}
