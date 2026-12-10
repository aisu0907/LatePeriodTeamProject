// MainHUDWidget.h

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/Slot/SlotSelectorTypes.h"
#include "MainHUDWidget.generated.h"

class UTrapPanelWidget;
class UTextBlock;

UCLASS()
class UMainHUDWidget : public UUserWidget
{
    GENERATED_BODY()
public:
    //トラップパネル取得用
    UTrapPanelWidget* GetTrapPanel() const { return TrapPanel; }

private:
    //トラップUI
    UPROPERTY(meta = (BindWidget)) 
    TObjectPtr <UTrapPanelWidget> TrapPanel;
};