// MainHUDWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/Slot/SlotSelectorTypes.h"
#include "MainHubWidget.generated.h"

class USlotSelectorWidget;

UCLASS()
class UMainHUDWidget : public UUserWidget
{
    GENERATED_BODY()
public:
    USlotSelectorWidget* GetTrapSelector() const { return TrapSelector; }
protected:
    UPROPERTY(meta = (BindWidget)) TObjectPtr<USlotSelectorWidget> TrapSelector;
};