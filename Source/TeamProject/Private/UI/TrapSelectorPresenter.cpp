// TrapSelectorPresenter.cpp
#include "UI/TrapSelectorPresenter.h"
#include "TrapPlacementComponent.h"
#include "TrapBase.h"
#include "UI/Slot/SlotSelectorWidget.h"
#include "UI/ActorIconSubsystem.h"
#include "UI/MainHUDWidget.h"
#include "Engine/TextureRenderTarget2D.h"

void UTrapSelectorPresenter::Init(UTrapPlacementComponent* InPlacement, 
                                  USlotSelectorWidget* InSelector,
                                  UMainHUDWidget* InHUD)
{
    Placement = InPlacement;
    Selector = InSelector;
    HUD = InHUD;

    if (!Placement || !Selector) { return; }

    // 全トラップのアイコンを先に撮影
    Icons.Reset();
    Names.Reset();

    if (UWorld* World = Placement->GetWorld())
    {
        if (auto* Sub = World->GetSubsystem<UActorIconSubsystem>())
        {
            for (const TSubclassOf<ATrapBase>& TrapClass : Placement->GetTrapList())
            {
                //アイコン撮影
                Icons.Add(Sub->GetIcon(TrapClass));

                // 名前(CDOから読むのでスポーン不要)
                const ATrapBase* CDO = TrapClass ? GetDefault<ATrapBase>(TrapClass) : nullptr;
                Names.Add(CDO ? CDO->GetTrapName() : FText::GetEmpty());
            }
        }
    }

    Placement->OnSelectionChanged.AddUObject(this, &UTrapSelectorPresenter::Refresh);
    Refresh(Placement->GetSelectedIndex());   // 初期表示
}

void UTrapSelectorPresenter::Shutdown()
{
    if (Placement)
    {
        //登録を外す
        Placement->OnSelectionChanged.RemoveAll(this);
    }
}

void UTrapSelectorPresenter::Refresh(int32 SelectedIndex)
{
    if (!Placement || !Selector) { return; }

    //名前表示
    if (HUD)
    {
        HUD->SetTrapName(Names.IsValidIndex(SelectedIndex) ? Names[SelectedIndex]
            : FText::GetEmpty());
    }

    const FSlotView Empty;
    const int32 Num = Placement->GetTrapList().Num();

    //トラップがない場合
    if (Num == 0)
    {
        Selector->SetDisplay(Empty, Empty, Empty);
        return;
    }

    const int32 Prev = (SelectedIndex - 1 + Num) % Num;
    const int32 Next = (SelectedIndex + 1) % Num;

    // 1個: 中央のみ / 2個: 中央+右 / 3個以上: 3つ表示
    const bool bShowPrev = (Num >= 3);
    const bool bShowNext = (Num >= 2);

    //トラップ表示
    Selector->SetDisplay(
        bShowPrev ? MakeSlotView(Prev) : Empty,
        MakeSlotView(SelectedIndex),
        bShowNext ? MakeSlotView(Next) : Empty);
    
}

FSlotView UTrapSelectorPresenter::MakeSlotView(int32 Index) const
{
    FSlotView V;
    if (Icons.IsValidIndex(Index))
    {
        //画像を入れる
        V.Icon = Icons[Index];
    }
    return V;
}