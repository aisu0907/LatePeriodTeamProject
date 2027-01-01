// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ShareWidget.h"
#include "GamePlayModeBase.h"
#include "GamePlayStateBase.h"
#include "Constans/Consts.h"
#include "Blueprint/WidgetTree.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"

UShareWidget::UShareWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	//得点マークの見た目
	WinMarkBrush.DrawAs = ESlateBrushDrawType::RoundedBox;
	WinMarkBrush.OutlineSettings.RoundingType = ESlateBrushRoundingType::HalfHeightRadius;
	WinMarkBrush.ImageSize = FVector2D(256.f, 256.f);
}

void UShareWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	//GameMode・GameState取得
	const AGamePlayModeBase*  GM = GetWorld()->GetAuthGameMode<AGamePlayModeBase>();
	const AGamePlayStateBase* GS = AGamePlayStateBase::GetState(this);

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

//得点表示マーク作成設定用
void UShareWidget::InitWinMarks(int32 MaxWin)
{
	CreateMarks(Player1WinBox, Player1Marks, MaxWin);
	CreateMarks(Player2WinBox, Player2Marks, MaxWin);
}

//得点表示マーク作成用
void UShareWidget::CreateMarks(UHorizontalBox* Box, TArray<TObjectPtr<UImage>>& OutMarks, int32 Num)
{
	if (!Box || !WidgetTree) { return; }

	//箱を初期化
	Box->ClearChildren();
	OutMarks.Reset();

	//マーク作成
	for (int32 i = 0; i < Num; ++i)
	{
		UImage* Mark = WidgetTree->ConstructWidget<UImage>();
		Mark->SetBrush(WinMarkBrush);
		Mark->SetColorAndOpacity(EmptyColor);

		UHorizontalBoxSlot* BoxSlot = Box->AddChildToHorizontalBox(Mark);
		BoxSlot->SetPadding(FMargin(4.f, 0.f));
		BoxSlot->SetVerticalAlignment(VAlign_Center);

		OutMarks.Add(Mark);
	}
}

//勝利数更新
void UShareWidget::UpdateWinCount(int32 PlayerIndex, int32 WinCount)
{
	switch (PlayerIndex)
	{
	//1P処理
	case Consts::PLAYER_1:
		WinCountSet(Player1Marks, Player1Color, WinCount);
		break;
	//2P処理
	case Consts::PLAYER_2:
		WinCountSet(Player2Marks, Player2Color, WinCount);
		break;

	default:
		return;
		break;
	}
}

//勝利数表示
void UShareWidget::WinCountSet(const TArray<TObjectPtr<UImage>>& Marks, const FLinearColor& WinColor, int32 WinCount)
{
	//得点分色を塗る
	for (int32 i = 0; i < Marks.Num(); ++i)
	{
		Marks[i]->SetColorAndOpacity(i < WinCount ? WinColor : EmptyColor);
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

//現在フェーズ表示 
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