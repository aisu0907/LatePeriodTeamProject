// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GamePlayModeBase.generated.h"

class AAdventurerCharacter;
class ATrapPlacementZone;
class UAudioDataAsset;
class AGamePlayStateBase;
class UShareWidget;
enum class EAdventurerState : uint8;
enum class EGamePhase : uint8;

//プレイヤーIndex
UENUM(BlueprintType)
enum class EPlayerIndex : uint8
{
	Player1,
	Player2,
};

UCLASS()
class TEAMPROJECT_API AGamePlayModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:

	AGamePlayModeBase();

	//トラップフェーズ終了用
	void TrapPhaseEnd();

	//トラップフェーズの残り秒数取得用
	float GetTrapRemainingTime() const;

	//ラウンド勝敗判定
	void RoundWin(AAdventurerCharacter* Player);

	//プレイヤースタート位置設定用
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

protected:

	virtual void BeginPlay() override;

private:

	void Result();

	//ラウンドリセット用
	void RoundReset(EAdventurerState NewState);

	//フェーズセット用
	void ChangePhase(EGamePhase NewPhase);

	//Zoneの表示切り替え用
	void SetZonesVisible(bool bVisible);


	UPROPERTY(EditDefaultsOnly, Category = "Phase")
	float TrapPhaseTime = 60.f;

	//必要勝利数
	UPROPERTY( EditAnywhere, Category = "PlayerWin")
	int32 VictoryConditions = 2;

	UPROPERTY()
	TObjectPtr<AGamePlayStateBase> GS;

	//トラップフェーズタイマー
	FTimerHandle TrapPhaseTimerHandle;

	//設置エリア格納用
	UPROPERTY()
	TArray<TObjectPtr<ATrapPlacementZone>> Zones;

	// BGMデータ収納用
	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<UAudioDataAsset> BGMAudioData;
	
	// SEデータ収納用
	UPROPERTY(EditAnywhere, Category = "Audio")
	TObjectPtr<UAudioDataAsset> SEAudioData;

	//ログインした順に0,1
	UPROPERTY()
	int32 NextPlayerIndex = 0;

	//共有UI用
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UShareWidget> ShareWidgetClass;

	UPROPERTY()
	TObjectPtr<UShareWidget> ShareWidget;

	UPROPERTY(EditDefaultsOnly, Category = "Level")
	TSoftObjectPtr<UWorld> TitleLevel;
};
