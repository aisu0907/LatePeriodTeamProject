// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlayStateBase.h"
#include "Constans/Consts.h"

//コンストラクタ
AGamePlayStateBase::AGamePlayStateBase()
{
	PlayerWin.Init(0, Consts::MAX_PLAYER);
}

//State取得用
AGamePlayStateBase* AGamePlayStateBase::GetState(const UObject* WorldContext)
{
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull) : nullptr;
	return World ? World->GetGameState<AGamePlayStateBase>() : nullptr;
}

//フェーズ変更用
void AGamePlayStateBase::SetPhase(EGamePhase NewPhase)
{
	if (Phase == NewPhase)
		return;

	Phase = NewPhase;
}

//プレイヤー勝利数取得用
int32 AGamePlayStateBase::GetPlayerWin(int32 PlayerIndex) const
{
	return PlayerWin.IsValidIndex(PlayerIndex) ? PlayerWin[PlayerIndex] : 0;
}

//プレイヤー勝利数加算用
void AGamePlayStateBase::AddPlayerWin(int32 PlayerIndex)
{
	if (PlayerWin.IsValidIndex(PlayerIndex))
	{
		++PlayerWin[PlayerIndex];
	}
}

//勝利数リセット用
void AGamePlayStateBase::ResetPlayerWins()
{
	for (int32& Win : PlayerWin) { Win = 0; }
}


float AGamePlayStateBase::GetTrapRemainingTime() const
{
	return FMath::Max(0.f, PhaseEndTime - GetWorld()->GetTimeSeconds());
}