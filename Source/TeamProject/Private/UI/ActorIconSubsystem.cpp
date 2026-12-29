// ActorIconSubsystem.cpp

#include "UI/ActorIconSubsystem.h"
#include "Components/MeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Engine/DirectionalLight.h"
#include "Components/DirectionalLightComponent.h"
#include "ShaderCompiler.h" 

void UActorIconSubsystem::EnsureCapture()
{
    //キャッシュにあったら
    if (Capture) return;

    //アクター生成
    UWorld* W = GetWorld();
    if (!W) return;
    CaptureHolder = W->SpawnActor<AActor>();

    //アクター設定
    USceneComponent* Root = NewObject<USceneComponent>(CaptureHolder);
    CaptureHolder->SetRootComponent(Root);
    Root->RegisterComponent();
    CaptureHolder->SetActorLocation(FVector(0, 0, 100000));   // ゲーム空間から遠ざける

    //カメラ生成
    Capture = NewObject<USceneCaptureComponent2D>(CaptureHolder);
    Capture->SetupAttachment(Root);
    Capture->RegisterComponent();

    //カメラ設定
    Capture->bCaptureEveryFrame = false;
    Capture->bCaptureOnMovement = false;
    Capture->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_UseShowOnlyList;
    Capture->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
    //背景に余計なものを映さない
    Capture->ShowFlags.SetEyeAdaptation(false);
    Capture->ShowFlags.SetAtmosphere(false);
    Capture->ShowFlags.SetFog(false);
    Capture->ShowFlags.SetCloud(false);

    // 撮影用ライト
    FActorSpawnParameters LightParams;
    LightParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    CaptureLight = W->SpawnActor<ADirectionalLight>(
        FVector(0, 0, 100000), FRotator(-45.f, 45.f, 0.f), LightParams);

    if (CaptureLight)
    {
        if (UDirectionalLightComponent* LightComp =
            Cast<UDirectionalLightComponent>(CaptureLight->GetLightComponent()))
        {
            LightComp->SetIntensity(5.f);

            LightComp->ForwardShadingPriority = 0;

            // ゲーム世界に影響させない: チャンネル0を外し、チャンネル1だけにする
            LightComp->LightingChannels.bChannel0 = false;
            LightComp->LightingChannels.bChannel1 = true;
            LightComp->LightingChannels.bChannel2 = false;

            LightComp->MarkRenderStateDirty();
        }
    }
}

UTextureRenderTarget2D* UActorIconSubsystem::GetIcon(TSubclassOf<AActor> ActorClass)
{
    //アクターがなかった・アクターがすでに撮られていた
    if (!ActorClass) return nullptr;
    if (auto* Found = Cache.Find(ActorClass)) return *Found;

    //カメラ生成
    EnsureCapture();
    if (!Capture || !CaptureHolder) return nullptr;

    FActorSpawnParameters P;
    P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    
    //カメラの近くに撮影用アクターを生成
    AActor* Preview = GetWorld()->SpawnActor<AActor>(
        ActorClass, CaptureHolder->GetActorLocation() + FVector(300, 0, 0), FRotator::ZeroRotator, P);
    if (!Preview) return nullptr;
    Preview->SetActorEnableCollision(false);

    //アクターの画角を調整
    // メッシュだけを対象にバウンズを作る
    FBox Box(ForceInit);
    TArray<UMeshComponent*> Meshes;
    Preview->GetComponents<UMeshComponent>(Meshes);
    for (UMeshComponent* Mesh : Meshes)
    {
        Mesh->SetLightingChannels(false, true, false);

        if (Mesh->IsVisible())
        {
            Box += Mesh->Bounds.GetBox();
        }
    }

    FVector Origin, Extent;

    if (Box.IsValid)
    {
        Box.GetCenterAndExtents(Origin, Extent);
    }
    else
    {
        // メッシュが1つも無いアクターは従来の方法にフォールバック
        Preview->GetActorBounds(false, Origin, Extent);
    }

    const float Radius = Extent.Size();    
    const float Dist = Radius * 1.8f;
    const FVector CamPos = Origin + FVector(-Dist * 0.7f, 0, Radius * 0.7f);
    Capture->SetWorldLocationAndRotation(CamPos, (Origin - CamPos).Rotation());

    //写真を撮影
    UTextureRenderTarget2D* RT = NewObject<UTextureRenderTarget2D>(this);
    RT->ClearColor = FLinearColor(0, 0, 0, 1);
    RT->InitCustomFormat(256, 256, PF_B8G8R8A8, false);
    RT->UpdateResourceImmediate(true);

    Capture->TextureTarget = RT;
    Capture->ShowOnlyActors.Reset();
    Capture->ShowOnlyActors.Add(Preview);
    
#if WITH_EDITOR
    if (GShaderCompilingManager)
    {
        GShaderCompilingManager->FinishAllCompilation(); //マテリアルコンパイル完了まで待機
    }
#endif
    Capture->CaptureScene();

    FlushRenderingCommands();

    Capture->ShowOnlyActors.Reset();
    Preview->Destroy();
    Cache.Add(ActorClass, RT);
    return RT;
}

//ライト削除
void UActorIconSubsystem::Deinitialize()
{
    if (CaptureLight) { CaptureLight->Destroy();  CaptureLight = nullptr; }
    if (CaptureHolder) { CaptureHolder->Destroy(); CaptureHolder = nullptr; }
    Capture = nullptr;
    Cache.Empty();

    Super::Deinitialize();
}