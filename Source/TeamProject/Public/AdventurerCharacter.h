// Fill out your copyright notice in the Description page of Project Settings.
//AdventurerCharacter.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "AdventurerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UTrapPlacementComponent; //トラップ設置Comp
class ATrapBase; //トラップベース
class APickUpItem; //アイテム
class UAnimSequence; //アニメーション
class AGamePlayModeBase; 
class UMainHUDWidget;
class UTrapSelectorPresenter;
class UTrapPanelWidget;

//プレイヤーの状態管理用
UENUM(BlueprintType)
enum class EAdventurerState : uint8
{
    PlayMode,
    TrapMode,
    Inoperable,
};

UCLASS()
class TEAMPROJECT_API AAdventurerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AAdventurerCharacter();

    // 外部からのプレイヤーの状態参照
    UFUNCTION(BlueprintPure, Category = "Player")
    EAdventurerState GetAdventurerState() const { return AdventurerState; }

    UFUNCTION(BlueprintPure, Category = "Player")
    int32 GetPlayerIndex() const { return PlayerIndex; }

    // Called every frame
    virtual void Tick(float DeltaTime) override;

    // Called to bind functionality to input
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    // 手に持っているアイテム
    UPROPERTY()
    APickUpItem* HeldItem = nullptr;

    // バフ効果があるか
    bool bBuffActive = false;

    //アニメーション
    UPROPERTY(EditAnywhere, Category = "Animation")
    TObjectPtr<UAnimSequence> IdleAnim;

    UPROPERTY(EditAnywhere, Category = "Animation")
    TObjectPtr<UAnimSequence> WalkAnim;

    UPROPERTY(EditAnywhere, Category = "Animation")
    TObjectPtr<UAnimSequence> JumpAnim;

    //トラップに当たったらリスポーン
    UFUNCTION(BlueprintCallable, Category = "Player")
    void RespawnAtStart();

    //プレイヤーの位置リセット用
    UFUNCTION(BlueprintCallable, Category = "Player")
    void PlayerReset(EAdventurerState NewState);

    //プレイヤーの状態変更用
    UFUNCTION(BlueprintCallable, Category = "Player")
    void ChangeState(EAdventurerState NewState);

    //トラップ設置可能確認用
    bool CanPlaceMore() const { return TrapPlaceCount > 0; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

    // コントローラー接触時
    virtual void PossessedBy(AController* NewController) override;

    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
    
    // 接触時処理
    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

  
private:	

#pragma region InputFunction

    // 移動操作
    UFUNCTION()
    void Move(const FInputActionValue& Value);

    // 視点操作
    UFUNCTION()
    void Look(const FInputActionValue& Value);

    // トラップ設置操作
    void PlaceTrap();

    // トラップ回転操作
    void TrapRotate();

    // トラップスロット操作
    void TrapSlotChange(const FInputActionValue& Value);

    //一時停止
    void Pause();

    UFUNCTION()
    void Cancel();

    //phaseスキップ
    UFUNCTION()
    void PhaseSkip();

    // アイテム使用関数
    UFUNCTION()
    void UseHeldItem();

    //移動系リセット用
    void ResetMovementState(const FTransform& NewTransform);

#pragma endregion InputFunction

    //追加コンポーネントまとめ
#pragma region Component
    //カメラアームコンポーネント
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    USpringArmComponent* CameraBoom;

    //カメラコンポーネント
    UPROPERTY(VisibleAnywhere, Category = "Camera")
    UCameraComponent* FollowCamera;

    //プレイヤーの移動管理用
    UPROPERTY()
    UCharacterMovementComponent* MoveSetting;
#pragma endregion Component

    //プレイヤーIputActionまとめ
#pragma region InputAction

    //インプットアクションコンポーネント
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputMappingContext* DefaultMappingContext;

    //移動アクション
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* MoveAction;

    //カメラアクション
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* LookAction;

    //ジャンプアクション
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* JumpAction;

    //アイテム使用アクション
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* UseAction;

    //トラップ設置アクション
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* PlaceTrapAction;

    //トラップ回転アクション
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* TrapRotateAction;

    //キャンセルアクション
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* CancelAction;

    //トラップスロットチェンジ
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* TrapSlotChangeAction;

    //キャラクターリセット
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* ResetAction;

    //一時停止
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* PauseAction;

    //トラップフェーズスキップ
    UPROPERTY(EditAnywhere, Category = "Input")
    UInputAction* PhaseSkipAction;


#pragma endregion InputAction

    //キャラクターのステータス設定
#pragma region CharacterSetting

    //キャラクタ移動スピード
    UPROPERTY(EditAnywhere, Category = "Character")
    float MoveSpeed = 0;
    
    //キャラクターの空中コントロール
    UPROPERTY(EditAnywhere, Category = "Character")
    float AirControllPower = 0;

    //カメラアーム距離
    UPROPERTY(EditAnywhere, Category = "Camera")
    float DefaultArmLength = 400.f;

    //カメラの移動スピード
    UPROPERTY(EditAnywhere, Category = "Camera")
    float CameraSpeed = 0;
    
    //初期位置
    UPROPERTY(VisibleAnywhere)
    FTransform StartTransform;

    //リスポーン位置
    UPROPERTY(VisibleAnywhere)
    FTransform SpawnTransform;

    //プレイヤーのトラップ設置回数
    UPROPERTY(EditAnywhere, Category = "Trap")
    int32 TrapPlaceCount = 5;


    //プレイヤーの状態リセット
    UPROPERTY(EditAnywhere, Category = "Character")
    EAdventurerState AdventurerState = EAdventurerState::TrapMode;

    
#pragma endregion CharacterSetting

    UPROPERTY(EditDefaultsOnly, Category = "Level")
    TSoftObjectPtr<UWorld> TitleLevel;

    UPROPERTY(EditDefaultsOnly, Category = "UI")
    TSubclassOf<UMainHUDWidget> MainHUDClass;

    UPROPERTY() 
    TObjectPtr<UMainHUDWidget> MainHUD;

    UPROPERTY() 
    TObjectPtr<UTrapSelectorPresenter> TrapPresenter;
    
    UPROPERTY(EditAnywhere)
    TObjectPtr<UTrapPlacementComponent> TrapPlacement;

    UPROPERTY()
    TObjectPtr<UTrapPanelWidget> TrapPanel;

    //ゲームモードクラス
    UPROPERTY()
    TObjectPtr<AGamePlayModeBase> GamePlayMode; 

    //アニメーション
    UPROPERTY()
    TObjectPtr<UAnimSequence>CurrentAnim;

    UPROPERTY(VisibleAnywhere)
    int32 PlayerIndex = INDEX_NONE;

    //UI初期化
    void SetupHUD();
};
