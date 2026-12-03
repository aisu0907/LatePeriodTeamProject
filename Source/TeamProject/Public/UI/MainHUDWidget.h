// MainHUDWidget.h

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/Slot/SlotSelectorTypes.h"
#include "MainHUDWidget.generated.h"

class USlotSelectorWidget;
class UTextBlock;

UCLASS()
class UMainHUDWidget : public UUserWidget
{
    GENERATED_BODY()
public:
    USlotSelectorWidget* GetTrapSelector() const { return TrapSelector; }

    // 選択中トラップの名前を表示する(空なら非表示)
    void SetTrapName(const FText& Name);
protected:
    //トラップUI
    UPROPERTY(meta = (BindWidget)) TObjectPtr<USlotSelectorWidget> TrapSelector;

    //トラップの名前
    UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TrapNameText;

    //残り設置回数
    UPROPERTY(meta = (BindWidgetOptional)) TObjectPtr<UTextBlock> TrapPlaceCount;
};