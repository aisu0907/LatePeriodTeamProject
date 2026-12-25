#include "FieldActors/RotatingBridge.h"

ARotatingBridge::ARotatingBridge()
{
    // Tickを有効化
    PrimaryActorTick.bCanEverTick = true;

    // 回転の中心を作成
    PivotRoot = CreateDefaultSubobject<USceneComponent>(TEXT("PivotRoot"));
    RootComponent = PivotRoot;

    // 上側の橋
    BridgeUpper = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BridgeUpper"));
    BridgeUpper->SetupAttachment(RootComponent);

    // 下側の橋
    BridgeLower = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BridgeLower"));
    BridgeLower->SetupAttachment(RootComponent);

    // 橋を動かせるようにする
    BridgeUpper->SetMobility(EComponentMobility::Movable);
    BridgeLower->SetMobility(EComponentMobility::Movable);
}

void ARotatingBridge::BeginPlay()
{
    Super::BeginPlay();
}

void ARotatingBridge::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Z軸を中心に回転
    FRotator Rotation(0.0f, RotationSpeed * DeltaTime, 0.0f);

    AddActorLocalRotation(Rotation);
}
