// TrapSelectorPresenter.h
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UI/Slot/SlotSelectorTypes.h"
#include "TrapSelectorPresenter.generated.h"

class UTrapPlacementComponent;
class USlotSelectorWidget;
class UTextureRenderTarget2D;

// トラップのゲームデータを、UI用データ(FSlotView)に変換してWidgetへ渡す
UCLASS()
class UTrapSelectorPresenter : public UObject
{
    GENERATED_BODY()
public:
    // ゲームデータとUIを結びつける(1回だけ呼ぶ)
    void Init(UTrapPlacementComponent* InPlacement, USlotSelectorWidget* InSelector);

    // 破棄時に通知の登録を外す用
    void Shutdown();

private:
    void Refresh(int32 SelectedIndex);
    FSlotView MakeSlotView(int32 Index) const;

    UPROPERTY() TObjectPtr<UTrapPlacementComponent> Placement;
    UPROPERTY() TObjectPtr<USlotSelectorWidget> Selector;

    // TrapList と同じインデックスで対応する撮影済み画像
    UPROPERTY() TArray<TObjectPtr<UTextureRenderTarget2D>> Icons;
};