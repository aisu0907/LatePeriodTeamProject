// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Trap/TrapBase.h"
#include "IceFloor.generated.h"

class UCharacterMovementComponent;

UCLASS()
class TEAMPROJECT_API AIceFloor : public ATrapBase
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AIceFloor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason)override;

	//基底の踏んだら発動を無効
	virtual bool CanTrigger(AActor* TriggeringActor)const override { return false; }

	UFUNCTION()
	void OnIceBeginOverLap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnIceEndOverlap(UPrimitiveComponent* overlappedComp, AActor* otherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	void ApplyIce(UCharacterMovementComponent* Move);
	void ReleaseIce(UCharacterMovementComponent* Move);

	//playフェーズ中
	bool IsIceActive()const;

	//フェーズに合わせて適応
	void SyncIce();

protected:
	//氷の摩擦
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ice", meta = (ClapMin="0.0"))
	float IceGroundFriction = 0.3f;

	//氷の減速
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ice", meta = (ClapMin = "0.0"))
	float IceBrakingDeceleration = 50.f;

private:
	//乗っているキャラを記録
	TSet<TWeakObjectPtr<UCharacterMovementComponent>>Overlapping;

	//キャラに低摩擦を適用
	TSet<TWeakObjectPtr<UCharacterMovementComponent>>AffectedMoves;

	//同期のタイマー
	FTimerHandle SyncTimer;

};
