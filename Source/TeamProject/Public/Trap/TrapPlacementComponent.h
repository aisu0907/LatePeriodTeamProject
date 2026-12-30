// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TrapPlacementComponent.generated.h"

class ATrapPlacementZone;
class ATrapBase;
class AAdventurerCharacter;
class UMaterialInterface;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnTrapSelectionChanged, int32 /*NewIndex*/);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class TEAMPROJECT_API UTrapPlacementComponent : public UActorComponent
{
	GENERATED_BODY()
	
public:	

	FOnTrapSelectionChanged OnSelectionChanged;

	// Sets default values for this actor's properties
	UTrapPlacementComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction) override;


	//選択中のインデックスを変更
	UFUNCTION(BlueprintCallable, Category = "Trap")
	void ChangeSelectTrapIndex(int32 Delta);

	// 入力アクションから呼ぶ
	UFUNCTION(BlueprintCallable, Category = "Trap")
	bool PlaceTrap();

	// トラップリスト取得用
	const TArray<TSubclassOf<ATrapBase>>& GetTrapList() const{ return TrapList; }

	//選択中番号取得用
	int32 GetSelectedIndex() const { return SelectedIndex; }

	// 視線トレースの長さ(cm)
	UPROPERTY(EditAnywhere, Category = "Trap")
	float TraceDistance = 1500.f;

protected:

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:

	void UpdateTarget();

	bool IsCellBlocked(const ATrapPlacementZone* Zone, const FVector& CellLocation) const;

	//プレビュー表示
	void UpdatePreview();

	//プレビュー非表示
	void DestroyPreview();

	bool bHasValidTarget = false;


	//選択したトラップ取り出し用
	TSubclassOf<ATrapBase> GetSelectedTrapClass() const;

	//設置出来るトラップを入れる用
	UPROPERTY(EditAnywhere, Category = "Trap")
	TArray<TSubclassOf<ATrapBase>> TrapList;

	//プレビュー用の半透明マテリアル(M_TrapPreview を指定)
	UPROPERTY(EditAnywhere, Category = "TrapModel")
	TObjectPtr<UMaterialInterface> PreviewMaterial;

	//選択してるトラップの番号
	UPROPERTY(VisibleAnywhere, Category = "Trap")
	int32 SelectedIndex = 0;

	//
	TObjectPtr<AAdventurerCharacter> Player;

	//設置位置
	FVector TargetLocation = FVector::ZeroVector;

	//設置マス
	FIntPoint TargetCell = FIntPoint::ZeroValue;

	//設置エリア
	TWeakObjectPtr<ATrapPlacementZone> TargetZone;
	
	//プレビュー用アクター
	UPROPERTY(Transient)
	TObjectPtr<ATrapBase> PreviewTrap;

};