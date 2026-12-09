// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "GamePlayStateBase.generated.h"

//フェーズ管理用
UENUM(BlueprintType)
enum class EGamePhase : uint8
{
	Trap,
	Play,
	Result,
};

UCLASS()
class TEAMPROJECT_API AGamePlayStateBase : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	
	// フェーズ取得用
	UFUNCTION(BlueprintPure)
	EGamePhase GetPhase() const { return Phase; }

	// フェーズセット用
	void SetPhase(EGamePhase NewPhase);

	static AGamePlayStateBase* GetState(const UObject* WorldContext);

private:
	EGamePhase Phase = EGamePhase::Trap;
};
