// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Trap/TrapBase.h"
#include "LandmineTrap.generated.h"

class UNiagaraSystem;

class USphereComponent;

UCLASS()
class TEAMPROJECT_API ALandmineTrap : public ATrapBase
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALandmineTrap();

protected:
	virtual void ActivateTrap_Implementation(AActor* TriggeringActor) override;

	//踏んだ判定用(小さめ)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> TriggerSphere;

	//爆発の範囲(半径)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap", meta = (ClampMin = "0.0"))
	float ExplosionRadius = 300.f;

	//爆発のパーティクル(Cascade)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trap|Effect")
	TObjectPtr<UParticleSystem> ExplosionEffect;

	//エフェクトの大きさ調整用
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Trap|Effect")
	FVector ExplosionEffectScale = FVector(1.f);

	//ノックバックの強さ
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap|Knockback", meta = (ClampMin = "0.0"))
	float KnockbackStrength = 1200.f;

	//上方向
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap|Knockback", meta = (ClampMin = "0.0"))
	float KnockbackUpStrength = 500.f;

	//爆発の演出用(エフェクト・サウンドなどをBPで繋ぐ)
	UFUNCTION(BlueprintImplementableEvent, Category = "Trap")
	void OnExploded();
	//爆発後にフェーズを見張るタイマー
	FTimerHandle RespawnWatchTimer;
	//Play フェーズが終わったら地雷を元に戻す
	void ResetLandMine();
	void WatchForRespawn();

};
