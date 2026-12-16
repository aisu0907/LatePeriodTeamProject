// Fill out your copyright notice in the Description page of Project Settings.

#include "FieldActors/CheckPoint.h"
#include "Constans/Consts.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ACheckPoint::ACheckPoint()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	//ÉÅÉbÉVÉÖçÏê¨
	CheckPointMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BoxMesh"));
	CheckPointMesh->SetupAttachment(Root);
	CheckPointMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	//ìñÇΩÇËîªíËçÏê¨
	CheckPointCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("GoalCollision"));
	CheckPointCollision->SetupAttachment(Root);
	CheckPointCollision->SetBoxExtent(FVector(100.f, 100.f, 100.f));
	CheckPointCollision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	CheckPointCollision->SetGenerateOverlapEvents(true);

	UsePoint.Init(0, Consts::MAX_PLAYER);
}

// Called when the game starts or when spawned
void ACheckPoint::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACheckPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

bool ACheckPoint::PlayerCheck(const int32 PlayerIndex)
{
	if (!UsePoint[PlayerIndex])
	{
		UsePoint[PlayerIndex] = false;
		return true;
	}

	return false;
}

void ACheckPoint::ResetCheckPoint()
{
	for (int32 i = 0; i < UsePoint.Num(); i++)
	{
		UsePoint[i] = true;
	}
}