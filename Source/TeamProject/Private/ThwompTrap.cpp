// Fill out your copyright notice in the Description page of Project Settings.


#include "ThwompTrap.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "GamePlayModeBase.h"
#include "AdventurerCharacter.h"
// Sets default values
AThwompTrap::AThwompTrap()
{
	PrimaryActorTick.bCanEverTick = true;

	TrapMesh->SetCollisionProfileName(TEXT("BlockAll"));

	HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
	HitBox->SetBoxExtent(FVector(100.f));
	SetupTriggerVolume(HitBox);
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

	HitBox->OnComponentBeginOverlap.AddDynamic(this, &AThwompTrap::OnHitBoxOverlap);
	GetWorldTimerManager().SetTimer(Timer, this, &AThwompTrap::StartFall, Interval, true);
}

void AThwompTrap::StartFall()
{
	
	if (TrapState == ETrapState::Disabled || Move != EMove::Idle) { return; }
	Move = EMove::Falling;
}

// Called every frame
void AThwompTrap::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector Loc = GetActorLocation();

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
}

void AThwompTrap::ApplyDrop()
{
	const FVector Offset(0.f, 0.f, DropAmount);
	TrapMesh->SetRelativeLocation(MeshHome - Offset);
	HitBox->SetRelativeLocation(BoxHome - Offset);

}


void AThwompTrap::OnHitBoxOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (Move != EMove::Falling) { return; }
	if (!GamePlayMode || GamePlayMode->GetGamePhase() != EGamePhase::Play) { return; }
	
	AAdventurerCharacter* Player = Cast<AAdventurerCharacter>(OtherActor);
	if (!Player) { return; }

	if (TryGuard(OtherActor)) { return; }

	// そのプレイヤー自身の初期位置へ戻す
	Player->RespawnAtStart();
	}
