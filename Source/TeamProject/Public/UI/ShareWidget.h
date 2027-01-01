// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Misc/Optional.h"
#include "ShareWidget.generated.h"

class UTextBlock;
class UImage;
class UHorizontalBox;
enum class EGamePhase : uint8;



UCLASS()
class TEAMPROJECT_API UShareWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UShareWidget(const FObjectInitializer& ObjectInitializer);

	//得点表示マーク作成設定用
	void InitWinMarks(int32 MaxWin);

	//勝利数更新
	void UpdateWinCount(int32 PlayerIndex, int32 WinCount);

protected:

	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


private:

	//得点表示マーク作成用
	void CreateMarks(UHorizontalBox* Box, TArray<TObjectPtr<UImage>>& OutMarks, int32 Num);

	//現在フェーズ表示 
	void UpdatePhaseText(EGamePhase Phase);

	//タイム表示
	void SetPhaseTimerText(int32 NewTime);

	//勝利数表示
	void WinCountSet(const TArray<TObjectPtr<UImage>>& Marks, const FLinearColor& WinColor, int32 WinCount);

	//フェーズタイマー
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PhaseTimerText;

	//前回表示した秒数
	int32 LastDisplayedTime = INDEX_NONE;

	//現在フェーズ
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> CurrentPhaseText;

	//前回表示したフェーズ
	TOptional<EGamePhase> LastPhase;

	//トラップフェーズテキストカラー
	UPROPERTY(EditDefaultsOnly, Category = "UI|Color")
	FLinearColor TrapPhaseColor = FLinearColor::Yellow;

	//1P得点表示エリア
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> Player1WinBox;

	//2P得点表示エリア
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> Player2WinBox;

	//ランフェーズテキストカラー
	UPROPERTY(EditDefaultsOnly, Category = "UI|Color")
	FLinearColor PlayPhaseColor = FLinearColor::Green;

	//得点マークの見た目
	UPROPERTY(EditDefaultsOnly, Category = "UI|Win")
	FSlateBrush WinMarkBrush;

	//無得点時の色
	UPROPERTY(EditDefaultsOnly, Category = "UI|Win")
	FLinearColor EmptyColor = FLinearColor(0.1f, 0.1f, 0.1f, 0.8f);

	//1Pの色
	UPROPERTY(EditDefaultsOnly, Category = "UI|Win")
	FLinearColor Player1Color = FLinearColor::Red;

	//2Pの色
	UPROPERTY(EditDefaultsOnly, Category = "UI|Win")
	FLinearColor Player2Color = FLinearColor::Blue;

	//1P得点
	UPROPERTY(Transient)
	TArray<TObjectPtr<UImage>> Player1Marks;

	//2P得点
	UPROPERTY(Transient)
	TArray<TObjectPtr<UImage>> Player2Marks;
};
