// TrapSelectorPresenter.h
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UI/Slot/SlotSelectorTypes.h"
#include "TrapSelectorPresenter.generated.h"

class UTrapPlacementComponent;
class UTrapPanelWidget;
class UTextureRenderTarget2D;
class UTrapPanelWidget;

// トラップのゲームデータを、UI用データ(FSlotView)に変換してWidgetへ渡す
UCLASS()
class UTrapSelectorPresenter : public UObject
{
    GENERATED_BODY()
public:
    //ゲームデータとUIを結びつける用
    void Init(UTrapPlacementComponent* InPlacement, UTrapPanelWidget* InPanel, int32 PlaceCount);

    //破棄時に通知の登録を外す用
    void Shutdown();

private:
    void Refresh(int32 SelectedIndex);
    FSlotView MakeSlotView(int32 Index) const;

    //設置コンポーネント
    UPROPERTY() 
    TObjectPtr<UTrapPlacementComponent> Placement;

    //トラップUI
    UPROPERTY()
    TObjectPtr<UTrapPanelWidget> Panel;


    //撮影した写真保存用
    UPROPERTY() TArray<TObjectPtr<UTextureRenderTarget2D>> Icons;

    //トラップの名前
    UPROPERTY() TArray<FText> Names;


};