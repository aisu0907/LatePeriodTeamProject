// Fill out your copyright notice in the Description page of Project Settings.


#include "Trap/TrapPlacementZone.h"
#include "Components/BoxComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

// Sets default values
ATrapPlacementZone::ATrapPlacementZone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//オブジェクト生成
	ZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ZoneBox"));
	SetRootComponent(ZoneBox);
	ZoneBox->SetBoxExtent(FVector(500.f, 500.f, 5.f));

	ZoneBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ZoneBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	ZoneBox->SetCollisionResponseToChannel(ECC_Placement, ECR_Block);

	//可視化用メッシュ
	ZoneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ZoneVisual"));
	ZoneMesh->SetupAttachment(ZoneBox);
	ZoneMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision); // トレースに影響させない
	ZoneMesh->SetCastShadow(false);
	ZoneMesh->SetVisibility(false); //非表示
	
	//メッシュを設定
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(
		TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		ZoneMesh->SetStaticMesh(CubeMesh.Object);
	}

}

// Called when the game starts or when spawned
void ATrapPlacementZone::BeginPlay()
{
	Super::BeginPlay();
	
	const FVector Extent = ZoneBox->GetUnscaledBoxExtent();
	ZoneMesh->SetRelativeScale3D(Extent / 50.f);

	if (ZoneMaterial)
	{
		// 動的マテリアルを作ってマス数を渡す
		ZoneMID = UMaterialInstanceDynamic::Create(ZoneMaterial, this);
		ZoneMesh->SetMaterial(0, ZoneMID);

		const float TilesX = (Extent.X * 2.f) / CellSize;
		const float TilesY = (Extent.Y * 2.f) / CellSize;

		// まずは R=X, G=Y で試す。縦横が逆に見えたら TilesY, TilesX に入れ替える
		ZoneMID->SetVectorParameterValue(TEXT("TilesXY"),
			FLinearColor(TilesX, TilesY, 0.f, 0.f));
	}
}

//メッシュ表示を設定
void ATrapPlacementZone::SetZoneVisible(bool bVisible)
{
	if (ZoneMesh)
	{
		ZoneMesh->SetVisibility(bVisible);
	}
}

//トラップをマスの中心に吸着
bool ATrapPlacementZone::TrySnap(const FVector& WorldPoint, FVector& OutLocation, FIntPoint& OutCell) const
{
	//ワールド座標からローカル座標に変更
	const FTransform T = GetActorTransform();
	const FVector Local = T.InverseTransformPositionNoScale(WorldPoint);

	//1マス計算
	OutCell = FIntPoint(
		FMath::FloorToInt(Local.X / CellSize),
		FMath::FloorToInt(Local.Y / CellSize));

	//マスの中心を計算
	const FVector SnappedLocal(
		(OutCell.X + 0.5f) * CellSize,
		(OutCell.Y + 0.5f) * CellSize,
		Local.Z);

	//マス内判定
	const FVector Extent = ZoneBox->GetUnscaledBoxExtent();
	const float Half = CellSize * 0.5f;
	if (FMath::Abs(SnappedLocal.X) + Half > Extent.X ||
		FMath::Abs(SnappedLocal.Y) + Half > Extent.Y)
	{
		return false;
	}

	OutLocation = T.TransformPositionNoScale(SnappedLocal);
	return true;
}

//トラップが設置できるか
bool ATrapPlacementZone::IsCellFree(FIntPoint Cell) const
{
	const TWeakObjectPtr<AActor>* Found = Occupied.Find(Cell);
	return !Found || !Found->IsValid();
}

//トラップ設置演出
void ATrapPlacementZone::RegisterTrap(FIntPoint Cell, AActor* Trap)
{
	if (!Trap) { return; }

	Occupied.Add(Cell, Trap);
	OnCellOccupied(Cell, true);

}


void ATrapPlacementZone::ReleaseCell(FIntPoint Cell)
{
	if (Occupied.Remove(Cell) > 0)
	{
		OnCellOccupied(Cell, false);
	}
}
