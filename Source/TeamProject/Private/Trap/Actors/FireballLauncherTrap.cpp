// Fill out your copyright notice in the Description page of Project Settings.


#include "Trap/Actors/FireballLauncherTrap.h"

// Sets default values
AFireballLauncherTrap::AFireballLauncherTrap()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AFireballLauncherTrap::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFireballLauncherTrap::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

