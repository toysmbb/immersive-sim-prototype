#include "HUDStyleData.h"

UHUDStyleData::UHUDStyleData()
{
	AddState(EGuardState::Investigate, TEXT("INVESTIGATING"), FLinearColor(1.0f, 0.8f, 0.0f), 1);
	AddState(EGuardState::Alerted, TEXT("ALERTED"), FLinearColor(1.0f, 0.45f, 0.0f), 2);
	AddState(EGuardState::Suspicious, TEXT("SUSPICIOUS"), FLinearColor(1.0f, 0.2f, 0.0f), 3);
	AddState(EGuardState::Chase, TEXT("CHASE"), FLinearColor::Red, 4);
	AddState(EGuardState::Combat, TEXT("COMBAT"), FLinearColor::Red, 5);
}

bool UHUDStyleData::IsInRange(const APawn* Player, const APawn* Guard) const
{
	return Player && Guard && FVector::DistSquared(Player->GetActorLocation(), Guard->GetActorLocation()) <= FMath::Square(MaxShowDistance);
}

void UHUDStyleData::AddState(EGuardState State, const TCHAR* Text, const FLinearColor& Color, int32 Priority)
{
	FAwarenessStyle& Entry = States.Add(State);
	Entry.Text = FText::FromString(Text);
	Entry.Color = Color;
	Entry.Priority = Priority;
}
