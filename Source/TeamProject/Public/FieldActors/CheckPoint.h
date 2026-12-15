// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CheckPoint.generated.h"

class UBoxComponent;
class UStaticMeshComponent;

UCLASS()
class TEAMPROJECT_API ACheckPoint : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACheckPoint();

	UFUNCTION()
	void ResetCheckPoint();

	UFUNCTION()
	bool PlayerCheck(const int32 PlayerIndex);


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "Ignore")
	TArray<bool> UsePoint;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> CheckPointMesh;

	//ƒRƒŠƒWƒ‡ƒ“
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UBoxComponent> CheckPointCollision;
};
