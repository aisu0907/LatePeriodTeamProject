// MainHUDWidget.cpp

#include "UI/MainHUDWidget.h"
#include "Components/TextBlock.h"

void UMainHUDWidget::SetTrapName(const FText& Name)
{
    if (!TrapNameText) { return; }

    TrapNameText->SetText(Name);
    TrapNameText->SetVisibility(Name.IsEmpty() ? ESlateVisibility::Hidden
        : ESlateVisibility::HitTestInvisible);
}