// Fill out your copyright notice in the Description page of Project Settings.


#include "Trap/Actors/ThwompTrap.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "GamePlayStateBase.h"
#include "AdventurerCharacter.h"

#include "Audio/AudioHelper.h"
// Sets default values
AThwompTrap::AThwompTrap()
{
	PrimaryActorTick.bCanEverTick = true;

	TrapMesh->SetCollisionProfileName(TEXT("BlockAll"));

	HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
	HitBox->SetBoxExtent(FVector(100.f));
	SetupTriggerVolume(HitBox);

	ActivationDelay = 0.f;
	CooldownTime = 0.2f;
}

// Called when the game starts or when spawned
void AThwompTrap::BeginPlay()
{
	Super::BeginPlay();

	MeshHome = TrapMesh->GetRelativeLocation();
	BoxHome = HitBox->GetRelativeLocation();

	//
	if (bAutoFallDistance)
	{
		const FBoxSphereBounds B = TrapMesh->Bounds;
		const float BottomZ = B.Origin.Z - B.BoxExtent.Z;
		FallDistance = FMath::Max(BottomZ - GetActorLocation().Z, 0.f);
	}
}

bool AThwompTrap::CanTrigger(AActor* TriggeringActor) const
{
	if (Move != EMove::Falling) { return false; }

	return Super::CanTrigger(TriggeringActor);

}

void AThwompTrap::ActivateTrap_Implementation(AActor* TriggeringActor)
{
	
	Audio::PlaySEAtLocation(this, AudioTags::SE_Trap_Thwomp, GetActorLocation());

	AAdventurerCharacter* Player = Cast<AAdventurerCharacter>(TriggeringActor);
	if (!Player) { return; }

	// シールドがあれば防ぐ
	if (TryGuard(Player)) { return; }

	// そのプレイヤー自身の初期位置へ戻す
	Player->RespawnAtStart();
}

//void AThwompTrap::StartFall()
//{
//	if (TrapState == ETrapState::Disabled || Move != EMove::Idle) { return; }
//	if (!GamePlayMode || GamePlayMode->GetGamePhase() != EGamePhase::Play) { return; }
//
//	Move = EMove::Falling;
//}

// Called every frame
void AThwompTrap::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Move == EMove::Falling)
	{
		DropAmount += FallSpeed * DeltaTime;
		if (DropAmount >= FallDistance)
		{
			DropAmount = FallDistance;
			Move = EMove::Rising;
		}
		ApplyDrop();
	}
	else if (Move == EMove::Rising)
	{
	

		DropAmount -= RiseSpeed * DeltaTime;
		if (DropAmount <= 0.f)
		{
			DropAmount = 0.f;
			Move = EMove::Idle;
		}
		ApplyDrop();
	}
	else
	{
		//ゲーム中出ないときはカウントしない
		if (TrapState == ETrapState::Disabled || !GS || GS->GetPhase() != EGamePhase::Play)
		{
			IdleTime = 0.f;
			return;
		}

		//カウントをして落とす
		IdleTime += DeltaTime;
		if (IdleTime >= Interval)
		{
			IdleTime = 0.f;
			Move = EMove::Falling;
		}
	}
}

void AThwompTrap::ApplyDrop()
{
	const FVector Offset(0.f, 0.f, DropAmount);
	TrapMesh->SetRelativeLocation(MeshHome - Offset);
	HitBox->SetRelativeLocation(BoxHome - Offset);

}
