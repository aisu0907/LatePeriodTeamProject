//// Fill out your copyright notice in the Description page of Project Settings.
//
//#pragma once
//
//#include "CoreMinimal.h"
//#include "Subsystems/GameInstanceSubsystem.h"
//#include "Tickable.h"
//#include "FadeSubsystem.generated.h"
//
///** BP用: フェード完了通知 */
//DECLARE_DYNAMIC_DELEGATE(FFadeFinishedDynamic);
//
//UCLASS()
//class TEAMPROJECT_API UFadeSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
//{
//	GENERATED_BODY()
//
//public:
//	//FadeSubsysytem取得用
//	static UFadeSubsystem* Get(const UObject* WorldContext);
//	
//	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
//	virtual void Deinitialize() override;
//
//
//	//---------------------------------------------------------------------------
//	//  C++用
//	//--------------------------------------------------------------------------- 
//	
//	//フェードアウト（画面を暗くする）
//	void FadeOut(float Duration, FSimpleDelegate OnFinished = FSimpleDelegate());
//	//フェードイン（画面を明るくする）
//	void FadeIn(float Duration, FSimpleDelegate OnFinished = FSimpleDelegate());
//	
//	//---------------------------------------------------------------------------
//	//  BP用
//	//--------------------------------------------------------------------------- 
//	
//	UFUNCTION(BlueprintCallable, Category = "Fade")
//	void FadeOutBP(float Duration, const FFadeFinishedDynamic& OnFinished,
//		bool bAutoFadeInAfterMapLoad = false, float AutoFadeInTime = 0.5f);
//
//	UFUNCTION(BlueprintCallable, Category = "Fade")
//	void FadeInBP(float Duration, const FFadeFinishedDynamic& OnFinished);
//
//	UFUNCTION(BlueprintCallable, Category = "Fade")
//	//画面の明度を指定する
//	void SetFadeImmediate(float Alpha);	
//
//	UFUNCTION(BlueprintCallable, Category = "Fade")
//	bool IsFading() const { return bFading; }
//
//	UFUNCTION(BlueprintCallable, Category = "Fade")
//	void SetFadeColor(const FLinearColor& Color) { FadeColor = Color; ApplyAlpha(); }
//
//	// FTickableGameObject
//	virtual void Tick(float DeltaTime) override;
//	//Tick制御用
//	virtual bool IsTickable() const override { return bFading; }
//	virtual bool IsTickableWhenPaused() const override { return true; } // ポーズ中も動かす
//	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(UFadeSubsystem, STATGROUP_Tickables); }
//
//private:
//	//フェード開始
//	void StartFade(float To, float Duration, FSimpleDelegate OnFinished);
//	//ウェジェット生成
//	void EnsureWidget();
//	//反映処理
//	void ApplyAlpha();
//
//	TSharedPtr<SBorder> FadeWidget;
//	FLinearColor FadeColor = FLinearColor::Black;
//	FSimpleDelegate Finished;
//	FDelegateHandle PostLoadMapHandle;
//
//	//現在の明るさ
//	float CurrentAlpha = 0.f;
//	//開始時の明るさ
//	float StartAlpha = 0.f;
//	//目標の明るさ
//	float TargetAlpha = 0.f;
//	//経過時間
//	float Elapsed = 0.f;
//	//フェードに必要な時間
//	float Total = 0.f;
//	//フェードしているかどうか
//	bool  bFading = false;
//
//	static constexpr int32 FadeZOrder = 10000; // 最前面
//
//};
