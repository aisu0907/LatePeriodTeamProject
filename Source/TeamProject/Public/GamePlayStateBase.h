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

	AGamePlayStateBase();

	//State取得用
	static AGamePlayStateBase* GetState(const UObject* WorldContext);

	//フェーズ取得用
	UFUNCTION(BlueprintPure)
	EGamePhase GetPhase() const { return Phase; }

	//フェーズ変更用
	void SetPhase(EGamePhase NewPhase);

	//Trap フェーズの残り秒数
	UFUNCTION()
	float GetTrapRemainingTime() const;

	//------------------勝利数-------------------
	
	//プレイヤー勝利数取得用
	int32 GetPlayerWin(int32 PlayerIndex) const;

	//プレイヤー勝利数加算用
	void AddPlayerWin(int32 PlayerIndex);
	//勝利数リセット用
	void ResetPlayerWins();

	//--------------------------------------------


private:

	//プレイヤーの勝利数
	UPROPERTY(VisibleAnywhere, Category = "PlayerWin")
	TArray<int32> PlayerWin;

	float PhaseEndTime = 0.f;
	//現在フェーズ
	EGamePhase Phase = EGamePhase::Trap;

};
