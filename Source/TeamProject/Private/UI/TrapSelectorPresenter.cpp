// TrapSelectorPresenter.cpp
#include "UI/TrapSelectorPresenter.h"
#include "Trap/TrapPlacementComponent.h"
#include "Trap/TrapBase.h"
#include "UI/ActorIconSubsystem.h"
#include "UI/TrapPanelWidget.h"
#include "Engine/TextureRenderTarget2D.h"

void UTrapSelectorPresenter::Init(UTrapPlacementComponent* InPlacement, UTrapPanelWidget* InPanel, int32 PlaceCount)
{
    Placement = InPlacement;
    Panel = InPanel;

    if (!Placement || !Panel) { return; }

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
    
    //初期表示
    Refresh(Placement->GetSelectedIndex());   //トラップスロット
    Panel->PlaceCountRefresh(PlaceCount); //設置可能数
}

void UTrapSelectorPresenter::Shutdown()
{
    if (Placement)
    {
        //登録を外す
        Placement->OnSelectionChanged.RemoveAll(this);
    }
}

//トラップUI初期表示
void UTrapSelectorPresenter::Refresh(int32 SelectedIndex)
{
    if (!Placement || !Panel) { return; }

    const FSlotView Empty;
    const int32 Num = Placement->GetTrapList().Num();

    //トラップがない場合
    if (Num == 0)
    {
        Panel->TrapSlotRefresh(Empty, Empty, Empty, FText::GetEmpty());
        return;
    }

    const int32 Prev = (SelectedIndex - 1 + Num) % Num;
    const int32 Next = (SelectedIndex + 1) % Num;

    // 1個: 中央のみ / 2個: 中央+右 / 3個以上: 3つ表示
    const bool bShowPrev = (Num >= 3);
    const bool bShowNext = (Num >= 2);

    //トラップスロット表示
    Panel->TrapSlotRefresh(
        bShowPrev ? MakeSlotView(Prev) : Empty,
        MakeSlotView(SelectedIndex),
        bShowNext ? MakeSlotView(Next) : Empty,
        Names.IsValidIndex(SelectedIndex) ? Names[SelectedIndex] : FText::GetEmpty()
    );
    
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