#pragma once
#include "NativeGameplayTags.h"

namespace AudioTags
{
#pragma region BGM

#pragma region BGM_Title
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(BGM_Title);
#pragma endregion
#pragma region BGM_Stage
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(BGM_Stage1);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(BGM_RunPhase);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(BGM_TrapPhase);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(BGM_StagePick);
#pragma endregion

#pragma region BGM_Result
#pragma endregion

#pragma endregion BGM

#pragma region SE

#pragma region SE_Trap
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(SE_Trap_Place);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(SE_Trap_Landmine);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(SE_Trap_Spike);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(SE_Trap_Thwomp);
#pragma endregion

#pragma region SE_Player
#pragma endregion

#pragma region SE_Item
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(SE_Item_PickUp);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(SE_Item_Buff);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(SE_Item_Debuff);
#pragma endregion


#pragma region SE_UI
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(SE_UI_Click);
    UE_DECLARE_GAMEPLAY_TAG_EXTERN(SE_UI_SlotChange);

#pragma endregion

#pragma endregion SE
}