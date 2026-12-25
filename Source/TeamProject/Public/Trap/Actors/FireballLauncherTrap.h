// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Trap/TrapBase.h"
#include "FireballLauncherTrap.generated.h"

class USphereComponent;
class UParticleSystem;
class UParticleSystemComponent;

//下級
USTRUCT()
struct  FFireBall
{
	GENERATED_BODY()

	FVector Pos = FVector::ZeroVector;
	FVector vel = FVector::ZeroVector;
	float Age = 0.f;

	UPROPERTY()
	TObjectPtr<UParticleSystemComponent>FX = nullptr;
};

UCLASS()
class TEAMPROJECT_API AFireballLauncherTrap : public AActor
{
	GENERATED_BODY()
	
public:	
	AFireballLauncherTrap();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
