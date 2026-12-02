// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "TrapBase.h"
#include "ThwompTrap.generated.h"

class UBoxComponent;

UCLASS()
class TEAMPROJECT_API AThwompTrap : public ATrapBase
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AThwompTrap();
	virtual void Tick(float DeltaTime) override;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual bool CanTrigger(AActor* TriggeringActor)const override { return false; }

	UFUNCTION()
	void OnHitBoxOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	void StartFall();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Component")
	TObjectPtr<UBoxComponent>HitBox;

	UPROPERTY(EditAnywhere, Category = "Thwomp")float Interval = 4.f;//—Ž‰º‚ÌŠÔŠu
	UPROPERTY(EditAnywhere, Category = "Thwomp")bool bAutoFallDistance =true;//—Ž‰º‚ÌŠÔŠu
	UPROPERTY(EditAnywhere, Category = "Thwomp")float FallDistance = 400.f;//—Ž‰º‹——£
	UPROPERTY(EditAnywhere, Category = "Thwomp")float FallSpeed = 1500.f;//—Ž‰º‘¬“x
	UPROPERTY(EditAnywhere, Category = "Thwomp")float RiseSpeed = 200.f;//

private:
	void ApplyDrop();

	enum class EMove
	{
		Idle,
		Falling,
		Rising
	};
	EMove Move = EMove::Idle;
	FVector MeshHome=FVector::ZeroVector;
	FVector BoxHome = FVector::ZeroVector;
	float DropAmount = 0.f;
	FTimerHandle Timer;
};
