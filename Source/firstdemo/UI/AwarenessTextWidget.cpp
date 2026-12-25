#include "AwarenessTextWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "firstdemo/AI/Controllers/GuardAIController.h"
#include "firstdemo/Systems/AwarenessSubsystem.h"
#include "firstdemo/UI/HUDStyleData.h"

TSharedRef<SWidget> UAwarenessTextWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>();
		WidgetTree->RootWidget = Canvas;

		StateText = WidgetTree->ConstructWidget<UTextBlock>();
		StateText->SetJustification(ETextJustify::Center);
		StateText->SetVisibility(ESlateVisibility::Hidden);

		FSlateFontInfo Font = StateText->GetFont();
		Font.Size = 28;
		StateText->SetFont(Font);

		UCanvasPanelSlot* CanvasSlot = Canvas->AddChildToCanvas(StateText);
		CanvasSlot->SetAnchors(FAnchors(0.5f, 0.0f));
		CanvasSlot->SetAlignment(FVector2D(0.5f, 0.0f));
		CanvasSlot->SetPosition(FVector2D(0.0f, 60.0f));
		CanvasSlot->SetAutoSize(true);
	}

	return Super::RebuildWidget();
}

void UAwarenessTextWidget::NativeTick(const FGeometry& MyGeometry, float DeltaTime)
{
	Super::NativeTick(MyGeometry, DeltaTime);

	UWorld* World = GetWorld();
	if (!World || !StateText)
		return;

	const UAwarenessSubsystem* AwarenessSys = World->GetSubsystem<UAwarenessSubsystem>();
	if (!AwarenessSys)
		return;

	const UHUDStyleData* CurrentStyle = Style ? Style.Get() : GetDefault<UHUDStyleData>();
	const APawn* PlayerPawn = GetOwningPlayerPawn();
	const FAwarenessStyle* Best = nullptr;

	for (const TWeakObjectPtr<AGuardAIController>& Guard : AwarenessSys->GetGuards())
	{
		if (!Guard.IsValid() || !CurrentStyle->IsInRange(PlayerPawn, Guard->GetPawn()))
			continue;

		const FAwarenessStyle* Found = CurrentStyle->States.Find(Guard->GetGuardState());
		if (Found && (!Best || Found->Priority > Best->Priority))
			Best = Found;
	}

	if (!Best)
	{
		StateText->SetVisibility(ESlateVisibility::Hidden);
		return;
	}

	StateText->SetText(Best->Text);
	StateText->SetColorAndOpacity(FSlateColor(Best->Color));
	StateText->SetVisibility(ESlateVisibility::HitTestInvisible);
}
