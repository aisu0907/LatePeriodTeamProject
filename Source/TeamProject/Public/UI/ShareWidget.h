// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShareWidget.generated.h"

class UTextBlock;

/**
 * 
 */
UCLASS()
class TEAMPROJECT_API UShareWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetPhaseTimer(int32 NewTime);
private:

	//フェーズタイマー
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PhaseTimerText;

	//現在フェーズ
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> CurretPhaseText;

};
