// Fill out your copyright notice in the Description page of Project Settings.

#include "GamePlayModeBase.h"
#include "AdventurerCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerStart.h"
#include "TrapPlacementZone.h"
#include "Audio/AudioHelper.h"
#include "GamePlayStateBase.h"
#include "Constans/Consts.h"

using enum EGamePhase;


//コンストラクタ
AGamePlayModeBase::AGamePlayModeBase()
{
    PrimaryActorTick.bCanEverTick = true;
    PlayerWin.Init(0, Consts::MAX_PLAYER); // 要素0を2個
}

void AGamePlayModeBase::BeginPlay()
{
    Super::BeginPlay();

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

    // Audioをロード
    if (UAudioSubsystem* Audio = GetGameInstance()->GetSubsystem<UAudioSubsystem>())
    {
        Audio->RegisterAudioData(BGMAudioData);
        Audio->RegisterAudioData(SEAudioData);
    }
    
    GS = AGamePlayStateBase::GetState(this);

    if (!GS)
    {
        UE_LOG(LogTemp, Error, TEXT("BeginPlay: GS is null"));
        return;
    }

    // 初期フェーズ設定
    ChangePhase(Trap);
}

void AGamePlayModeBase::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);   // 追加

    //トラップフェーズじゃないなら
    if (!GS || GS->GetPhase() != Trap)
        return;

    //if (GEngine)
    //{
    //    GEngine->AddOnScreenDebugMessage(
    //        1,                  // Key(同じ値なら上書き表示される)
    //        0.f,                // 表示時間(毎フレーム更新するので 0 でOK)
    //        FColor::Yellow,
    //        FString::Printf(TEXT("Trap残り: %.1f"), GetTrapRemainingTime()));
    //}
}

//プレイヤースタート位置設定用
AActor* AGamePlayModeBase::ChoosePlayerStart_Implementation(AController* Player)
{
    // プレイヤーID判定
    const FName WantedTag = (NextPlayerIndex == 0) ? FName("1P") : FName("2P");
    ++NextPlayerIndex;

    // PlayerStartを探す
    for (TActorIterator<APlayerStart> It(GetWorld()); It; ++It)
    {
        // 一致するタグがある場合
        if (It->PlayerStartTag == WantedTag)
        {
            return *It;
        }
    }

    // 見つからなければ通常の挙動にフォールバック
    return Super::ChoosePlayerStart_Implementation(Player);
}
 
// フェーズ設定用
void AGamePlayModeBase::ChangePhase(EGamePhase NewPhase)
{
    // フェーズ変更時にタイマーをリセット
    GetWorldTimerManager().ClearTimer(TrapPhaseTimerHandle);

    if (GS)
        GS->SetPhase(NewPhase);
    
    // トラップフェーズの時
    if (GS->GetPhase() == Trap)
    {
        // BGMを再生
        Audio::PlayBGM(this, AudioTags::BGM_TrapPhase);

        SetZonesVisible(true); // 設置エリア表示

        // タイマー起動
        GetWorldTimerManager().SetTimer(
            TrapPhaseTimerHandle, this, &AGamePlayModeBase::TrapPhaseEnd,
            TrapPhaseTime, false);
    }
    else if (GS->GetPhase() == Play)
    {
        Audio::PlayBGM(this, AudioTags::BGM_RunPhase);

        SetZonesVisible(false); // 設置エリア非表示
    }
    else
    {
        SetZonesVisible(false); // 設置エリア非表示
    }
}

// トラップ設置ゾーン表示切り替え
void AGamePlayModeBase::SetZonesVisible(bool bVisible)
{
    for (ATrapPlacementZone* Zone : Zones)
    {
        if (Zone)
        {
            Zone->SetZoneVisible(bVisible);
        }
    }

}

// Trapフェーズ終了時用
void AGamePlayModeBase::TrapPhaseEnd()
{
    ChangePhase(Play);
    RoundReset(EAdventurerState::PlayMode);
}

// ラウンド勝敗判定
void AGamePlayModeBase::RoundWin(AAdventurerCharacter* Player)
{

    if (!Player ||!GS || GS->GetPhase() != Play)
        return;

    // プレイヤーの番号を取得
    int32 Index = Player->GetPlayerIndex();

    // 範囲外なら
    if (!PlayerWin.IsValidIndex(Index))
        return;

    // プレイヤーの勝利数を上げる
    ++PlayerWin[Index];

    // プレイヤーの勝利数がクリア可能だったら
    if (PlayerWin[Index] >= VictoryConditions)
    {
        Result();
    }
    else
    {
        ChangePhase(EGamePhase::Trap);
        RoundReset(EAdventurerState::TrapMode);
    }
}

// クリア処理
void AGamePlayModeBase::Result()
{
    Audio::StopBGM(this);
    UGameplayStatics::OpenLevel(this, FName(TEXT("/Game/Developer/BabaTakuma/title")));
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

float AGamePlayModeBase::GetTrapRemainingTime() const
{
    FTimerManager& TM = GetWorldTimerManager();

    if (!TM.IsTimerActive(TrapPhaseTimerHandle))
    {
        return 0.f;
    }

    //現在の秒数
    return TM.GetTimerRemaining(TrapPhaseTimerHandle);
}
