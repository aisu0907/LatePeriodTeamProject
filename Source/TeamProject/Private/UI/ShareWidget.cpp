// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ShareWidget.h"
#include "Components/TextBlock.h"
#include "GamePlayModeBase.h"
#include "GamePlayStateBase.h"
#include "Constans/Consts.h"

void UShareWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	//GameMode・GameState取得
	GM = GetWorld()->GetAuthGameMode<AGamePlayModeBase>();
	GS = AGamePlayStateBase::GetState(this);

	if (!GM || !GS || !PhaseTimerText) return;

	// トラップフェーズ中だけ表示
	EGamePhase Phase = GS->GetPhase();

	const bool bTrap = Phase == EGamePhase::Trap;
		PhaseTimerText->SetVisibility(bTrap ? ESlateVisibility::HitTestInvisible
			: ESlateVisibility::Collapsed);

	if (bTrap)
	{
		SetPhaseTimerText(FMath::CeilToInt(GM->GetTrapRemainingTime()));
	}

	UpdatePhaseText(Phase);
}

void UShareWidget::UpdateWinCount(int32 PlayerIndex)
{
	if (!GS) return;

	int32 wincount = GS->GetPlayerWin(PlayerIndex);

	switch (PlayerIndex)
	{
	case Consts::PLAYER_1:
		if(wincount >= 0)

		
		break;

	case Consts::PLAYER_2:
		if (wincount >= 0)

		break;

	default:
		break;
	}
}

//タイム表示
void UShareWidget::SetPhaseTimerText(int32 NewTime)
{
	if (!PhaseTimerText || NewTime == LastDisplayedTime) return;

	LastDisplayedTime = NewTime;

	const int32 Minutes = NewTime / 60;
	const int32 Seconds = NewTime % 60;
	PhaseTimerText->SetText(FText::FromString(
		FString::Printf(TEXT("%d:%02d"), Minutes, Seconds)));
}

void UShareWidget::UpdatePhaseText(EGamePhase Phase)
{
	if (!CurrentPhaseText || (LastPhase.IsSet() && LastPhase.GetValue() == Phase)) return;
	LastPhase = Phase;

	//現在フェーズ表示
	switch (Phase)
	{
	case EGamePhase::Trap:
		CurrentPhaseText->SetText(FText::FromString(
			FString::Printf(TEXT("トラップフェーズ"))));
		CurrentPhaseText->SetColorAndOpacity(FSlateColor(TrapPhaseColor));
		break;

	case EGamePhase::Play:
		CurrentPhaseText->SetText(FText::FromString(
			FString::Printf(TEXT("ランフェーズ"))));
		CurrentPhaseText->SetColorAndOpacity(FSlateColor(PlayPhaseColor));
		break;

	default:
		CurrentPhaseText->SetText(FText::GetEmpty());
		break;

	}
}