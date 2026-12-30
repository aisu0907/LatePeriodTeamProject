// Fill out your copyright notice in the Description page of Project Settings.


#include "Trap/TrapPlacementComponent.h"
#include "Trap/TrapPlacementZone.h"
#include "Trap/TrapBase.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "AdventurerCharacter.h"

// Sets default values
UTrapPlacementComponent::UTrapPlacementComponent()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryComponentTick.bCanEverTick = true;

}

void UTrapPlacementComponent::BeginPlay()
{
    Super::BeginPlay();

    //親クラスのAdventurerを取得
    Player = Cast<AAdventurerCharacter>(GetOwner());
}

//選択トラップ変更用
void UTrapPlacementComponent::ChangeSelectTrapIndex(int32 Delta)
{
    const int32 Num = TrapList.Num();

    //トラップが1個しか入ってなかったら
    if (Num == 0) { return; }

    const int32 Next = ((SelectedIndex + Delta) % Num + Num) % Num;
    if (Next == SelectedIndex) { return; }

    // ループする(負の値でも正しく回る)
    SelectedIndex = ((SelectedIndex + Delta) % Num + Num) % Num;
    OnSelectionChanged.Broadcast(SelectedIndex);
}


TSubclassOf<ATrapBase> UTrapPlacementComponent::GetSelectedTrapClass() const
{
    return TrapList.IsValidIndex(SelectedIndex) ? TrapList[SelectedIndex] : nullptr;
}

void UTrapPlacementComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (!Player || Player->GetAdventurerState() != EAdventurerState::TrapMode ||
        !Player->CanPlaceMore())
    { 
        bHasValidTarget = false;
        DestroyPreview(); 
        return;        
    }
     
    //見ているオブジェクト確認
    UpdateTarget();
    //プレビュー更新
    UpdatePreview();
}

//選択してるマス判定用
void UTrapPlacementComponent::UpdateTarget()
{
    bHasValidTarget = false;

    const APawn* Pawn = Cast<APawn>(GetOwner()); //プレイヤーを取得
    const APlayerController* Controller = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr; //コントローラーを取得

    //コントローラーを取得できない場合
    if (!Controller) { return; }

    //カメラの位置と向きを取得
    FVector CamLoc; FRotator CamRot;
    Controller->GetPlayerViewPoint(CamLoc, CamRot);

    //トレース設定
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(TrapPlacement), false, GetOwner());
    const FVector End = CamLoc + CamRot.Vector() * TraceDistance;

    //DrawDebugLine(GetWorld(), CamLoc, End, FColor::Red, false, 0.f, 0, 2.f);

    //トレース・ECC_Placementに当たらなかった
    if (!GetWorld()->LineTraceSingleByChannel(Hit, CamLoc, End, ECC_Placement, Params))
    {
        //UE_LOG(LogTemp, Warning, TEXT("Trap: no hit"));
        return;
    }

    ATrapPlacementZone* Zone = Cast<ATrapPlacementZone>(Hit.GetActor());
    
    //当たったオブジェクトがZoneじゃなかったら
    if (!Zone) { return; }

    // 板の表面(ローカルZ+側)から当たったときだけ有効(裏面は弾く)
    if (FVector::DotProduct(Hit.ImpactNormal, Zone->GetActorUpVector()) < 0.5f)
    {
        return;
    }

    // この面に置けるトラップが未設定ならプレビューも出さない
    const TSubclassOf<ATrapBase> SelectedClass = GetSelectedTrapClass();
    if (!SelectedClass) { return; }


    //スナップと空き確認
    FVector Snapped; FIntPoint Cell;
    if (Zone->TrySnap(Hit.ImpactPoint, Snapped, Cell)
        && Zone->IsCellFree(Cell) 
        && !IsCellBlocked(Zone, Snapped))
    {
        bHasValidTarget = true;
        
        //ターゲットの情報を取得
        TargetLocation = Snapped;
        TargetCell = Cell;
        TargetZone = Zone;
    }
}

//プレビュー表示
void UTrapPlacementComponent::UpdatePreview()
{
    const TSubclassOf<ATrapBase> SelectedClass = GetSelectedTrapClass();

    //トラップが変わったら再生成
    if (PreviewTrap && PreviewTrap->GetClass() != SelectedClass.Get())
    {
        DestroyPreview();
    }

    //プレビューが未生成の場合
    if (!PreviewTrap && SelectedClass)
    {
        //アクター生成
        PreviewTrap = GetWorld()->SpawnActorDeferred<ATrapBase>(
            SelectedClass, FTransform::Identity, GetOwner(), nullptr,
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
        
        if (!PreviewTrap) { return; }

        //動作を停止
        PreviewTrap->SetActorEnableCollision(false);
        PreviewTrap->FinishSpawning(FTransform::Identity);
        PreviewTrap->SetActorTickEnabled(false);

        TInlineComponentArray<UPrimitiveComponent*> Primitives(PreviewTrap);
        for (UPrimitiveComponent* Prim : Primitives)
        {
            Prim->SetOnlyOwnerSee(true); //相手の画面には映さない
            Prim->SetCastShadow(false);

            //マテリアル変更
            UMeshComponent* Mesh = Cast<UMeshComponent>(Prim);
            if (Mesh && PreviewMaterial)
            {
                for (int32 i = 0; i < Mesh->GetNumMaterials(); ++i)
                {
                    Mesh->SetMaterial(i, PreviewMaterial);
                }
            }
        }
    }

    if (!PreviewTrap) { return; }

    const bool bShow = bHasValidTarget && TargetZone.IsValid();
    PreviewTrap->SetActorHiddenInGame(!bShow);
    if (bShow)
    {
        PreviewTrap->SetActorLocationAndRotation(TargetLocation, TargetZone->GetActorQuat());
    }
}

//プレビュー非表示
void UTrapPlacementComponent::DestroyPreview()
{
    if (PreviewTrap)
    {
        PreviewTrap->Destroy();
        PreviewTrap = nullptr;
    }
}

//トラップ設置用
bool UTrapPlacementComponent::PlaceTrap()
{
    const TSubclassOf<ATrapBase> ClassToSpawn = GetSelectedTrapClass();
    if (!bHasValidTarget || !TargetZone.IsValid() || !ClassToSpawn) { return false; }

    if (IsCellBlocked(TargetZone.Get(), TargetLocation)) { return false; }

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    const FTransform SpawnTransform(TargetZone->GetActorQuat(), TargetLocation);

    ATrapBase* Trap = GetWorld()->SpawnActor<ATrapBase>(ClassToSpawn, SpawnTransform, Params);
    //トラップ設置チェック
    if (!Trap) { return false; }

    TargetZone->RegisterTrap(TargetCell, Trap);
    return true;
}

//アクター接触判定用
bool UTrapPlacementComponent::IsCellBlocked(const ATrapPlacementZone* Zone, const FVector& CellLocation) const
{
    const float Half = Zone->CellSize * 0.5f;
    const FVector Center = CellLocation + Zone->GetActorUpVector() * Half;

    //足元や板との接触だけで弾かないよう大きさ調整
    const FCollisionShape Box = FCollisionShape::MakeBox(FVector(Half * 0.9f));

    FCollisionQueryParams QParams(SCENE_QUERY_STAT(TrapOverlap), false);

    //重なったら置けない
    return GetWorld()->OverlapAnyTestByChannel(
        Center, Zone->GetActorQuat(), ECC_Pawn, Box, QParams);
}

void UTrapPlacementComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    DestroyPreview();
    Super::EndPlay(EndPlayReason);
}
