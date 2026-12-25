#include "DetectionRadarWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "firstdemo/AI/Controllers/GuardAIController.h"
#include "firstdemo/AI/Components/DetectionComponent.h"
#include "firstdemo/Systems/AwarenessSubsystem.h"
#include "firstdemo/UI/DetectionIndicatorWidget.h"
#include "firstdemo/UI/HUDStyleData.h"

UDetectionRadarWidget::UDetectionRadarWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	IndicatorClass = UDetectionIndicatorWidget::StaticClass();
}

TSharedRef<SWidget> UDetectionRadarWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		Root = WidgetTree->ConstructWidget<UCanvasPanel>();
		WidgetTree->RootWidget = Root;
	}

	return Super::RebuildWidget();
}

void UDetectionRadarWidget::NativeTick(const FGeometry& MyGeometry, float DeltaTime)
{
	Super::NativeTick(MyGeometry, DeltaTime);

	UWorld* World = GetWorld();
	APlayerController* PC = GetOwningPlayer();
	if (!World || !PC || !PC->PlayerCameraManager || !Root || !IndicatorClass)
		return;

	const UAwarenessSubsystem* AwarenessSys = World->GetSubsystem<UAwarenessSubsystem>();
	if (!AwarenessSys)
		return;

	RemoveStaleIndicators();

	const UHUDStyleData* CurrentStyle = Style ? Style.Get() : GetDefault<UHUDStyleData>();
	const APawn* PlayerPawn = GetOwningPlayerPawn();
	const FVector CameraLocation = PC->PlayerCameraManager->GetCameraLocation();
	const float CameraYaw = PC->PlayerCameraManager->GetCameraRotation().Yaw;

	for (const TWeakObjectPtr<AGuardAIController>& Guard : AwarenessSys->GetGuards())
	{
		if (!Guard.IsValid())
			continue;

		const APawn* GuardPawn = Guard->GetPawn();
		const UDetectionComponent* DetectionComp = Guard->GetDetectionComp();
		const EGuardState State = Guard->GetGuardState();

		float Alpha = 0.0f;
		if (DetectionComp && CurrentStyle->IsInRange(PlayerPawn, GuardPawn))
		{
			const bool bHunting = State == EGuardState::Chase || State == EGuardState::Combat;
			Alpha = bHunting ? 1.0f : DetectionComp->GetDetectionAlpha();
		}

		UDetectionIndicatorWidget* Indicator = Indicators.FindRef(Guard);
		if (Alpha <= 0.0f)
		{
			if (Indicator)
			{
				Indicator->ResetFill();
				Indicator->SetVisibility(ESlateVisibility::Collapsed);
			}
			continue;
		}

		if (!Indicator)
		{
			Indicator = CreateIndicator(CurrentStyle->IndicatorSize);
			if (!Indicator)
				continue;
			Indicators.Add(Guard, Indicator);
		}

		const float TargetYaw = (GuardPawn->GetActorLocation() - CameraLocation).Rotation().Yaw;
		Indicator->SetRenderTransformAngle(FMath::FindDeltaAngleDegrees(CameraYaw, TargetYaw));
		Indicator->SetVisibility(ESlateVisibility::HitTestInvisible);

		Indicator->UpdateFill(Alpha, CurrentStyle->DefaultDetectionColor, DeltaTime, CurrentStyle->FillSpeed);
	}
}

UDetectionIndicatorWidget* UDetectionRadarWidget::CreateIndicator(const FVector2D& Size)
{
	UDetectionIndicatorWidget* Indicator = CreateWidget<UDetectionIndicatorWidget>(GetOwningPlayer(), IndicatorClass);
	if (!Indicator)
		return nullptr;

	UCanvasPanelSlot* CanvasSlot = Root->AddChildToCanvas(Indicator);
	CanvasSlot->SetAnchors(FAnchors(0.5f, 0.5f));
	CanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
	CanvasSlot->SetPosition(FVector2D::ZeroVector);
	CanvasSlot->SetSize(Size);

	return Indicator;
}

void UDetectionRadarWidget::RemoveStaleIndicators()
{
	for (auto It = Indicators.CreateIterator(); It; ++It)
	{
		if (It.Key().IsValid())
			continue;

		if (It.Value())
			It.Value()->RemoveFromParent();
		It.RemoveCurrent();
	}
}
