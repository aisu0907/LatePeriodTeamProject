//// Fill out your copyright notice in the Description page of Project Settings.
//
//
//#include "Fade/FadeSubsystem.h"
//#include "Engine/GameInstance.h"
//#include "Engine/GameViewportClient.h"
//#include "Kismet/GameplayStatics.h"
//#include "Widgets/Layout/SBorder.h"
//#include "Styling/CoreStyle.h"
//
//
//namespace
//{
//	// BP用デリゲートを C++用 FSimpleDelegate に変換
//	FSimpleDelegate ToSimple(const FFadeFinishedDynamic& Dynamic)
//	{
//		if (!Dynamic.IsBound()) { return FSimpleDelegate(); }
//		return FSimpleDelegate::CreateLambda([Dynamic]() { Dynamic.ExecuteIfBound(); });
//	}
//}
//
////Subsystem取得用
//UFadeSubsystem* UFadeSubsystem::Get(const UObject* WorldContext)
//{
//	UGameInstance* GI = UGameplayStatics::GetGameInstance(WorldContext);
//	return GI ? GI->GetSubsystem<UFadeSubsystem>() : nullptr;
//}
//
//void UFadeSubsystem::Initialize(FSubsystemCollectionBase& Collection)
//{
//	Super::Initialize(Collection);
//	PostLoadMapHandle = FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &UFadeSubsystem::HandlePostLoadMap);
//}
//
//void UFadeSubsystem::Deinitialize()
//{
//	FCoreUObjectDelegates::PostLoadMapWithWorld.Remove(PostLoadMapHandle);
//	PostLoadMapHandle.Reset();
//
//	if (FadeWidget.IsValid())
//	{
//		if (UGameInstance* GI = GetGameInstance())
//		{
//			if (UGameViewportClient* VC = GI->GetGameViewportClient())
//			{
//				VC->RemoveViewportWidgetContent(FadeWidget.ToSharedRef());
//			}
//		}
//		FadeWidget.Reset();
//	}
//
//	Super::Deinitialize();
//}
//
////ウェジェット生成
//void UFadeSubsystem::EnsureWidget()
//{
//	if (FadeWidget.IsValid()) { return; }
//
//	UGameInstance* GI = GetGameInstance();
//	UGameViewportClient* VC = GI ? GI->GetGameViewportClient() : nullptr;
//	if (!VC) { return; }
//
//	FadeWidget = SNew(SBorder)
//		.BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
//		.BorderBackgroundColor(FLinearColor(0, 0, 0, 0))
//		.Visibility(EVisibility::HitTestInvisible); // 入力は素通し (遷移中に入力を止めたいなら Visible)
//
//	// ViewportClient 側に載せるので、レベル遷移をまたいで残る
//	VC->AddViewportWidgetContent(FadeWidget.ToSharedRef(), FadeZOrder);
//}
//
////反映処理
//void UFadeSubsystem::ApplyAlpha()
//{
//	if (FadeWidget.IsValid())
//	{
//		FadeWidget->SetBorderBackgroundColor(FLinearColor(FadeColor.R, FadeColor.G, FadeColor.B, CurrentAlpha));
//	}
//}
//
////画面の明度を指定する
//void UFadeSubsystem::SetFadeImmediate(float Alpha)
//{
//	EnsureWidget();
//	bFading = false;
//	CurrentAlpha = FMath::Clamp(Alpha, 0.f, 1.f);
//	ApplyAlpha();
//}
//
//void UFadeSubsystem::FadeOut(float Duration, FSimpleDelegate OnFinished) { StartFade(1.f, Duration, MoveTemp(OnFinished)); }
//void UFadeSubsystem::FadeIn(float Duration, FSimpleDelegate OnFinished) { StartFade(0.f, Duration, MoveTemp(OnFinished)); }
//
////フェード開始
//void UFadeSubsystem::StartFade(float To, float Duration, FSimpleDelegate OnFinished)
//{
//	EnsureWidget();
//
//	StartAlpha = CurrentAlpha;
//	TargetAlpha = To;
//	Elapsed = 0.f;
//	Total = Duration;
//	Finished = MoveTemp(OnFinished);
//
//	if (Duration <= KINDA_SMALL_NUMBER)
//	{
//		CurrentAlpha = To;
//		ApplyAlpha();
//		bFading = false;
//		Finished.ExecuteIfBound();
//		Finished.Unbind();
//		return;
//	}
//
//	bFading = true;
//}
//
//void UFadeSubsystem::Tick(float DeltaTime)
//{
//	Elapsed += DeltaTime;
//	const float T = FMath::Clamp(Elapsed / Total, 0.f, 1.f);
//	CurrentAlpha = FMath::Lerp(StartAlpha, TargetAlpha, T);
//	ApplyAlpha();
//
//	if (T >= 1.f)
//	{
//		bFading = false;
//		FSimpleDelegate Local = MoveTemp(Finished); // コールバック内で次のフェードを開始しても安全にする
//		Finished.Unbind();
//		Local.ExecuteIfBound();
//	}
//}