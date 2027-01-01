// Fill out your copyright notice in the Description page of Project Settings.

#include "GamePlayModeBase.h"
#include "AdventurerCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "Trap/TrapPlacementZone.h"
#include "Audio/AudioHelper.h"
#include "GamePlayStateBase.h"
#include "Constans/Consts.h"
#include "UI/ShareWidget.h"

using enum EGamePhase;


//コンストラクタ
AGamePlayModeBase::AGamePlayModeBase()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AGamePlayModeBase::BeginPlay()
{
    Super::BeginPlay();

    //State取得
    GS = AGamePlayStateBase::GetState(this);

    if (UGameplayStatics::GetPlayerController(this, 1) == nullptr)
    {
        // プレイヤー2を作成
        UGameplayStatics::CreatePlayer(this, 1, true);
    }

    // ワールド内のTrapZoneを格納する
    for (TActorIterator<ATrapPlacementZone> It(GetWorld()); It; ++It)
    {
        Zones.Add(*It);
    }

    //共有ウェジェット生成
    if (ShareWidgetClass)
    {
        ShareWidget = CreateWidget<UShareWidget>(GetWorld(), ShareWidgetClass);
        if (ShareWidget)
        {
            ShareWidget->AddToViewport();
            ShareWidget->InitWinMarks(VictoryConditions);
        }
    }

    // Audioをロード
    if (UAudioSubsystem* Audio = GetGameInstance()->GetSubsystem<UAudioSubsystem>())
    {
        Audio->RegisterAudioData(BGMAudioData);
        Audio->RegisterAudioData(SEAudioData);
    }
    
    if (!GS)
    {
        UE_LOG(LogTemp, Error, TEXT("BeginPlay: GS is null"));
        return;
    }

    //初期フェーズ設定
    ChangePhase(Trap);
}

//プレイヤースタート位置設定用
AActor* AGamePlayModeBase::ChoosePlayerStart_Implementation(AController* Player)
{
    //プレイヤーID判定
    const FName WantedTag = (NextPlayerIndex == 0) ? FName("1P") : FName("2P");
    ++NextPlayerIndex;

    //PlayerStartを探す
    for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
    {
        //一致するタグがある場合
        if (It->PlayerStartTag == WantedTag)
        {
            return *It;
        }
    }

    //見つからなければ通常の挙動にフォールバック
    return Super::ChoosePlayerStart_Implementation(Player);
}
 
//フェーズ設定用
void AGamePlayModeBase::ChangePhase(EGamePhase NewPhase)
{
    //フェーズ変更時にタイマーをリセット
    GetWorldTimerManager().ClearTimer(TrapPhaseTimerHandle);

    if (!GS) { return; }

    //フェーズ変更
    GS->SetPhase(NewPhase);
    
    //各フェーズ処理
    switch (NewPhase)
    {
    case Trap: //トラップフェーズ時
        //BGMを再生
        Audio::PlayBGM(this, AudioTags::BGM_TrapPhase);

        SetZonesVisible(true); //設置エリア表示

        //フェーズタイマー起動
        GetWorldTimerManager().SetTimer(
            TrapPhaseTimerHandle, this, &AGamePlayModeBase::TrapPhaseEnd,
            TrapPhaseTime, false);
        break;

    case Play: //プレイフェーズ時
        Audio::PlayBGM(this, AudioTags::BGM_RunPhase);

        SetZonesVisible(false); //設置エリア非表示
        break;

    default:
        SetZonesVisible(false); //設置エリア非表示
        break;
    }
}

//トラップ設置ゾーン表示切り替え
void AGamePlayModeBase::SetZonesVisible(bool bVisible)
{
    for (ATrapPlacementZone* Zone : Zones)
    {
        if (Zone)
        {
            // true(表示)・false(非表示)
            Zone->SetZoneVisible(bVisible);
        }
    }

}

//トラップフェーズの残り秒数取得用
float AGamePlayModeBase::GetTrapRemainingTime() const
{
    return FMath::Max(0.f, GetWorldTimerManager().GetTimerRemaining(TrapPhaseTimerHandle));
}

//Trapフェーズ終了時用
void AGamePlayModeBase::TrapPhaseEnd()
{
    if (!GS || GS->GetPhase() != Trap) { return; }

    ChangePhase(Play);
    RoundReset(EAdventurerState::PlayMode);
}

//ラウンド勝敗判定
void AGamePlayModeBase::RoundWin(AAdventurerCharacter* Player)
{

    if (!Player || !GS || GS->GetPhase() != Play) { return; }

    // プレイヤーの番号を取得
    const int32 Index = Player->GetPlayerIndex();

    //プレイヤー勝利数加算
    GS->AddPlayerWin(Index);

    //UI更新
    if (ShareWidget)
    {
        ShareWidget->UpdateWinCount(Index, GS->GetPlayerWin(Index));
    }

    // プレイヤーの勝利数がクリア可能だったら
    if (GS->GetPlayerWin(Index) >= VictoryConditions)
    {
        Result();
    }
    else
    {
        //トラップフェーズに移行
        ChangePhase(EGamePhase::Trap);
        RoundReset(EAdventurerState::TrapMode);
    }
}

// クリア処理
void AGamePlayModeBase::Result()
{
    Audio::StopBGM(this);
    UGameplayStatics::OpenLevelBySoftObjectPtr(this, TitleLevel);
}

// ラウンドリセット用
void AGamePlayModeBase::RoundReset(EAdventurerState NewState)
{
    UE_LOG(LogTemp, Warning, TEXT("RoundReset"));

    for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
    {
        APlayerController* PC = It->Get();
        if (!PC)
        {
            continue;
        }

        if (AAdventurerCharacter* Adventurer = Cast<AAdventurerCharacter>(PC->GetPawn()))
        {
            // プレイヤーの情報リセット
            Adventurer->PlayerReset(NewState);
        }
    }
}

