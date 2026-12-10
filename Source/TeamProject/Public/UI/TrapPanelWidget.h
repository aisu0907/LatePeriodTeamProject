// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/Slot/SlotSelectorTypes.h"
#include "TrapPanelWidget.generated.h"

class USlotSelectorWidget;
class UTextBlock;
class UTrapPlacementComponent;

UCLASS()
class TEAMPROJECT_API UTrapPanelWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	//トラップスロット表示更新
	void TrapSlotRefresh(const FSlotView& Prev,
		const FSlotView& Current,
		const FSlotView& Next,
		const FText& Name);

	//トラップのカウント表示更新用
	void PlaceCountRefresh(int32 PlaceCount);

	//表示/非表示切り替え
	void SetPanelVisible(bool bVisible);

private:

	//トラップUI
	UPROPERTY(meta = (BindWidget)) 
	TObjectPtr<USlotSelectorWidget> TrapSelector;

	//トラップの名前
	UPROPERTY(meta = (BindWidgetOptional)) 
	TObjectPtr<UTextBlock> TrapNameText;

	//残り設置回数
	UPROPERTY(meta = (BindWidgetOptional)) 
	TObjectPtr<UTextBlock> TrapPlaceCountText;
};
