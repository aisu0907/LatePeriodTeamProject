// Fill out your copyright notice in the Description page of Project Settings.


#include "GamePlayStateBase.h"

void AGamePlayStateBase::SetPhase(EGamePhase NewPhase)
{
	if (Phase == NewPhase)
		return;

	Phase = NewPhase;
}

AGamePlayStateBase* AGamePlayStateBase::GetState(const UObject* WorldContext)
{
	const UWorld* World = GEngine ? GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull) : nullptr;
	return World ? World->GetGameState<AGamePlayStateBase>() : nullptr;
}