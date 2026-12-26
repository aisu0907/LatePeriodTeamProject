// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Misc/Optional.h"
#include "ShareWidget.generated.h"

class UTextBlock;
enum class EGamePhase : uint8;



UCLASS()
class TEAMPROJECT_API UShareWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

protected:
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;


private:

	//現在フェーズ表示 
	void UpdatePhaseText(EGamePhase Phase);

	//タイム表示
	void SetPhaseTimerText(int32 NewTime);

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

	//ランフェーズテキストカラー
	UPROPERTY(EditDefaultsOnly, Category = "UI|Color")
	FLinearColor PlayPhaseColor = FLinearColor::Green;

};
