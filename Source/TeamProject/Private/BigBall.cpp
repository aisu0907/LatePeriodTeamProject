#include "BigBall.h"
#include "Components/SphereComponent.h"        
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"  
#include "GamePlayStateBase.h"

ABigBall::ABigBall()
{
 	
	PrimaryActorTick.bCanEverTick = true;

	//トリガーに合わせる
	PrimaryActorTick.TickGroup = TG_PostPhysics;

	//トラップ名
	TrapName = FText::FromString(TEXT("Ball"));
	
	TrapMesh->SetSimulatePhysics(true);
	TrapMesh->SetCollisionProfileName(TEXT("PhysicsActor"));

	USphereComponent* Sphere = CreateDefaultSubobject<USphereComponent>(TEXT("TriggerSphere"));
	Sphere->InitSphereRadius(60.f);
	SetupTriggerVolume(Sphere);
}
void ABigBall::BeginPlay()
{
	Super::BeginPlay();
	InitialLocation = TrapMesh->GetComponentLocation();
	InitialRotation = TrapMesh->GetComponentRotation();

	SyncTriggerBall();

	GetWorldTimerManager().SetTimer(RespawnTimer, this, &ABigBall::RespawnBall, RespawnTime, false);
}


void ABigBall::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//トリガーを追従させる
	SyncTriggerBall();

	const FVector Velocity = TrapMesh->GetPhysicsLinearVelocity();
	const float Speed = Velocity.Size();

	//速度上限
	if (Speed > MaxSpeed)
	{
		TrapMesh->SetPhysicsLinearVelocity(Velocity.GetSafeNormal() * MaxSpeed);
	}
	if (!bArmed)
	{
		if (Speed >= ArmSpeed) { bArmed = true; }
		return;
	}
	if (Speed <= DestroySpeed)
	{
		RespawnBall();
	}
}

void ABigBall::ActivateTrap_Implementation(AActor* TriggeringActor)
{
	if (!TriggeringActor) { return; }

	// シールドがあれば消費して終わり
	if (TryGuard(TriggeringActor)) { return; }

	SendToCheckpoint(TriggeringActor);
}

void ABigBall::RespawnBall()
{
	//速度をリセットしてから戻す
	TrapMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
	TrapMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	TrapMesh->SetWorldLocationAndRotation(InitialLocation, InitialRotation,
		false, nullptr, ETeleportType::TeleportPhysics);

	//戻したときに合わせる
	SyncTriggerBall();

	bArmed = false;//再スタートの時に生成直後の判定で消えないように

	//タイマーリセット
	GetWorldTimerManager().SetTimer(RespawnTimer, this, &ABigBall::RespawnBall,RespawnTime, false);
}

//トリガーの位置を合わせる
void ABigBall::SyncTriggerBall()
{
	if (TriggerVolume)
	{
		TriggerVolume->SetWorldLocation(TrapMesh->GetComponentLocation(),
			false, nullptr, ETeleportType::TeleportPhysics);
	}
}