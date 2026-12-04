// Fill out your copyright notice in the Description page of Project Settings.


#include "LandmineTrap.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "AdventurerCharacter.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Audio/AudioHelper.h"

#include "GamePlayModeBase.h"
#include "TimerManager.h"
// Sets default values
ALandmineTrap::ALandmineTrap()
{
	TriggerSphere = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerSphere"));
	TriggerSphere->SetSphereRadius(60.f);
	SetupTriggerVolume(TriggerSphere);	//親のBeginPlayでOverlapが登録される

	ActivationDelay = 0.4f;	//踏んでから0.4秒後に爆発
	CooldownTime = 1.f;
	bOneShot = true;		//一度爆発したら、もう発動しない
}


void ALandmineTrap::ActivateTrap_Implementation(AActor* TriggeringActor)
{
	if (ExplosionEffect)
	{
		UGameplayStatics::SpawnEmitterAtLocation(
			this,
			ExplosionEffect,
			GetActorLocation(),
			GetActorRotation(),
			ExplosionEffectScale
			
		);
	}

	Audio::PlaySEAtLocation(this, AudioTags::SE_Trap_Landmine,GetActorLocation());

	//演出と地雷本体を消す
	OnExploded();
	TrapMesh->SetVisibility(false);

	//フェーズが Play から変わったら復活させる(0.2秒ごとに確認)
	GetWorldTimerManager().SetTimer(
		RespawnWatchTimer, this, &ALandmineTrap::WatchForRespawn, 0.2f, true);

	//爆発範囲内のプレイヤーを初期位置へ戻す
	TArray<AActor*> Players;
	UGameplayStatics::GetAllActorsOfClass(this, AAdventurerCharacter::StaticClass(), Players);

	for (AActor* Actor : Players)
	{
		AAdventurerCharacter* Player = Cast<AAdventurerCharacter>(Actor);
		if (!Player)
			continue;

		//範囲外なら無視
		if (FVector::Dist(Player->GetActorLocation(), GetActorLocation()) > ExplosionRadius)
			continue;
		//ガード
		if (TryGuard(Player))
			continue;

		//ノックバック
		FVector Dir = Player->GetActorLocation() - GetActorLocation();
		Dir.Z = 0.f;
		Dir = Dir.GetSafeNormal();

		//方向が出ない場合は向きを逆へ飛ばす
		if (Dir.IsNearlyZero())
		{
			Dir = -Player->GetActorForwardVector();
		}

		const FVector LaunchVelocity = Dir * KnockbackStrength + FVector(0.f, 0.f, KnockbackUpStrength);

		Player->LaunchCharacter(LaunchVelocity, true, true);

	//	Player->RespawnAtStart();
	}
}

void ALandmineTrap::WatchForRespawn()
{
	//ゲームモードでないときに、またはゲームモード中なら復活しない
	if (!GamePlayMode || GamePlayMode->GetGamePhase() == EGamePhase::Play)
		return;

	GetWorldTimerManager().ClearTimer(RespawnWatchTimer);
	ResetLandMine();
}
void ALandmineTrap::ResetLandMine()
{
	//タイマー停止
	SetTrapEnabled(true);

	//見た目を復活
	TrapMesh->SetVisibility(true);
}