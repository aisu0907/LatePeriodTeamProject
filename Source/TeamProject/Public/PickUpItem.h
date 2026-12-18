// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GamePlayStateBase.h"
#include "PickUpItem.generated.h"
class USphereComponent;
class UStaticMeshComponent;
class UNiagaraSystem;

//カスケードも読み込めるように
class UParticleSystem;

//デバフ
class ACharacter;
class AAdventurerCharacter;

UENUM(BlueprintType)
enum  class EItemEffectType:uint8
{
	MoveSpeed	UMETA(DisplayName = "MoveSpeed"),
	JumpPower	UMETA(DisplayName = "JumpPower"),
	Vision		UMETA(DisplayName = "Vision"),
	TrapGuard	UMETA(DisplayName = "TrapGuard"),
	Slow		UMETA(DisplayName = "Slow"),
};

USTRUCT(BlueprintType)
struct  FItemEffectEntry
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EItemEffectType Type = EItemEffectType::MoveSpeed;

	// 1未満=デバフ、1より大きい=バフ(視界悪化では使わない)
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		meta = (ClampMin = "0.01",
			EditCondition = "Type == EItemEffectType::MoveSpeed ||Type == EItemEffectType::JumpPower||Type==EItemEffectType::Slow", 
			EditConditionHides))
	float Multiplier = 0.5f;

	// 視界悪化の強さ(0=ほぼ変化なし、3=最大)
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		meta = (ClampMin = "0.0", ClampMax = "1.0", EditCondition = "Type == EItemEffectType::Vision", EditConditionHides))
	float Intensity = 0.7f;

	// 視界悪化がかかるまでの秒数(0=即座)
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		meta = (ClampMin = "0.0", EditCondition = "Type == EItemEffectType::Vision", EditConditionHides))
	float FadeIn = 0.5f;

	// 視界悪化が消えるまでの秒数(0=即座)。Duration が終わってから、この秒数かけて戻る
	UPROPERTY(EditAnywhere, BlueprintReadWrite,
		meta = (ClampMin = "0.0", EditCondition = "Type == EItemEffectType::Vision", EditConditionHides))
	float FadeOut = 1.0f;
	
	//ランダム選択の時の選ばれやすさ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.0"))float Weight = 1.f;
	
	// 効果時間(秒)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ClampMin = "0.1"))
	float Duration = 5.f;

	// この効果の間だけ出し続けるエフェクト(任意)
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UNiagaraSystem* LoopEffect = nullptr;

	// ループエフェクト専用の調整(アイテム共通の Effect 設定とは別)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LoopEffect")
	FVector LoopOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LoopEffect")
	FRotator LoopRotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LoopEffect")
	FVector LoopScale = FVector(1.f);
	//デバフかどうか
	bool ISDebuff()const
	{
		switch (Type)
		{
		case EItemEffectType::Slow:
		case EItemEffectType::Vision:
			return true;
		case EItemEffectType::MoveSpeed:
		case EItemEffectType::JumpPower:
			return Multiplier < 1.f;
		default://シールドとか
			return false;
		}
	}
};

UCLASS()
class TEAMPROJECT_API APickUpItem : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	APickUpItem();

	void OnPickedUp(ACharacter* NewOwner);
	void Use();

	virtual void Tick(float DeltaTime) override;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	USphereComponent* Sphere;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* Mesh;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);
	
	// バフ中に出し続けるエフェクト
	UPROPERTY(EditAnywhere, Category = "Effect", meta = (DisplayName = "Buff"))
	UNiagaraSystem* PickupEffect = nullptr;

	// 使った瞬間に1回だけ出すエフェクト
	UPROPERTY(EditAnywhere, Category = "Effect", meta = (DisplayName = "Use"))
	UNiagaraSystem* UseEffect = nullptr;

	//カスケード版
	UPROPERTY(EditAnywhere, Category = "Effect", meta = (DisplayName = "USECascade"))
	UParticleSystem* UseParticle = nullptr;

	// (使用中)
	UPROPERTY(EditAnywhere, Category = "Effect", meta = (DisplayName = "BUFFCascade"))
	UParticleSystem* BuffParticle = nullptr;

	UPROPERTY(EditAnywhere, Category = "Effect")
		FRotator EffectRotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, Category = "Effect")
	FVector EffectScale = FVector(1.f);

	UPROPERTY(EditAnywhere, Category = "Effect")
	FVector EffectOffset = FVector::ZeroVector;

	//効果リスト
	UPROPERTY(EditAnywhere, Category = "Effects")
	TArray<FItemEffectEntry>Effects;

	//Onにすると、使ったと絹井ランダムに選出する
	UPROPERTY(EditAnywhere, Category = "Effect|Random")
	bool bRandomPick = false;

	//ランダムに選ぶ個数
	UPROPERTY(EditAnywhere, Category = "Effect|Random",
		meta = (ClampMin = "1",EditCondition = "bRandomPick"))
	int32 RandomPickCount = 1;

	void ApplyEntry(AAdventurerCharacter* Target, const FItemEffectEntry& Entry);

	//フェーズに応じて判定をON OFF
	void ApplyPhase(EGamePhase NewPhase);

	//初期位置に戻す
	void RespawnItem();

	FTransform InitialTransform;// 復活位置
	bool bConsumed = false;// 使用済みか
	bool bPhaseInitialized = false;// 最初のフェーズ反映が済んだか
	EGamePhase LastPhase = EGamePhase::Trap;// 前フレームのフェーズ
};
