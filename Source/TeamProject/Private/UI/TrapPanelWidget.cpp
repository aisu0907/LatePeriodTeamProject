// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/TrapPanelWidget.h"
#include "UI/Slot/SlotSelectorWidget.h"
#include "Components/TextBlock.h"

//トラップスロット表示更新
void UTrapPanelWidget::TrapSlotRefresh(const FSlotView& Prev,
	const FSlotView& Current,
	const FSlotView& Next,
	const FText& Name)
{

    TrapSelector->SetDisplay(Prev, Current, Next);

    if (TrapNameText)
    {
        TrapNameText->SetText(Name);
        TrapNameText->SetVisibility(Name.IsEmpty() ? ESlateVisibility::Hidden
            : ESlateVisibility::HitTestInvisible);
    }
}

//トラップ設置可能数表示更新
void UTrapPanelWidget::PlaceCountRefresh(int32 PlaceCount)
{
    if (TrapPlaceCountText)
    {
        TrapPlaceCountText->SetText(FText::FromString(FString::Printf(TEXT("残り設置可能数 : %d"), PlaceCount)));
    }
}

//表示/非表示切り替え
void UTrapPanelWidget::SetPanelVisible(bool bVisible)
{
    SetVisibility(bVisible ? ESlateVisibility::SelfHitTestInvisible
        : ESlateVisibility::Collapsed);
}
