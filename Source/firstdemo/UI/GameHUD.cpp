#include "GameHUD.h"
#include "Blueprint/UserWidget.h"
#include "firstdemo/UI/AwarenessTextWidget.h"
#include "firstdemo/UI/DetectionRadarWidget.h"
#include "firstdemo/UI/VitalsWidget.h"

AGameHUD::AGameHUD()
{
	Widgets.Add(UVitalsWidget::StaticClass());
	Widgets.Add(UAwarenessTextWidget::StaticClass());
	Widgets.Add(UDetectionRadarWidget::StaticClass());
}

void AGameHUD::BeginPlay()
{
	Super::BeginPlay();

	for (const TSubclassOf<UUserWidget>& WidgetClass : Widgets)
	{
		if (!WidgetClass)
			continue;

		if (UUserWidget* Widget = CreateWidget<UUserWidget>(GetOwningPlayerController(), WidgetClass))
		{
			Widget->SetVisibility(ESlateVisibility::HitTestInvisible);
			Widget->AddToViewport();
		}
	}
}
