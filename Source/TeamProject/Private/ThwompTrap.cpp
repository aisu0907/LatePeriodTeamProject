// Fill out your copyright notice in the Description page of Project Settings.


#include "ThwompTrap.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "GamePlayModeBase.h"
// Sets default values
AThwompTrap::AThwompTrap()
{
	PrimaryActorTick.bCanEverTick = true;

	HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
	HitBox->SetBoxExtent(FVector(100.f));
	SetupTriggerVolume(HitBox);
}

// Called when the game starts or when spawned
void AThwompTrap::BeginPlay()
{
	Super::BeginPlay();

	Home = GetActorLocation();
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
		Loc.Z = FallSpeed * DeltaTime;
		const float GroundZ = Home.Z - FallDIstance;

		if (Loc.Z <= GroundZ) { Loc.Z = GroundZ; Move = EMove::Rising; }
	}
	else if (Move == EMove::Rising)
	{
		Loc.Z += RiseSpeed * DeltaTime;
		if (Loc.Z >= Home.Z) { Loc.Z = Home.Z; Move = EMove::Idle; }
	}
	else
	{
		return;
	}

	SetActorLocation(Loc);
}
void AThwompTrap::OnHitBoxOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (Move != EMove::Falling) { return; }
	if (!GamePlayMode || GamePlayMode->GetGamePhase() != EGamePhase::Play) { return; }
	if (!Cast<APawn>(OtherActor)) { return; }

	if (TryGuard(OtherActor)) { return; }
	SendToCheckpoint(OtherActor);
}
