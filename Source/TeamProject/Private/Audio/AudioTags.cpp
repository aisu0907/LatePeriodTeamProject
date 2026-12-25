// Private/Audio/AudioTags.cpp
#include "Audio/AudioTags.h"

namespace AudioTags
{
#pragma region BGM

#pragma region BGM_Title
    UE_DEFINE_GAMEPLAY_TAG(BGM_Title, "Audio.BGM.Title")
#pragma endregion
  
#pragma region BGM_Stage
    UE_DEFINE_GAMEPLAY_TAG(BGM_Stage1,    "Audio.BGM.Stage1")
    UE_DEFINE_GAMEPLAY_TAG(BGM_RunPhase,    "Audio.BGM.RunPhase")
    UE_DEFINE_GAMEPLAY_TAG(BGM_TrapPhase, "Audio.BGM.TrapPhase")
    UE_DEFINE_GAMEPLAY_TAG(BGM_StagePick, "Audio.BGM.StagePick")
#pragma endregion

#pragma region BGM_Result
#pragma endregion

#pragma endregion // BGM

#pragma region SE

#pragma region SE_Trap
        UE_DEFINE_GAMEPLAY_TAG(SE_Trap_Place, "Audio.SE.Trap.Place")
        UE_DEFINE_GAMEPLAY_TAG(SE_Trap_Landmine, "Audio.SE.Trap.Landmine")
        UE_DEFINE_GAMEPLAY_TAG(SE_Trap_Spike, "Audio.SE.Trap.Spike")
        UE_DEFINE_GAMEPLAY_TAG(SE_Trap_Thwomp, "Audio.SE.Trap.Thwomp")

#pragma endregion

#pragma region SE_Player
#pragma endregion

#pragma region SE_Item
        UE_DEFINE_GAMEPLAY_TAG(SE_Item_PickUp, "Audio.SE.Item.PickUp")
        UE_DEFINE_GAMEPLAY_TAG(SE_Item_Buff, "Audio.SE.Item.Buff")
        UE_DEFINE_GAMEPLAY_TAG(SE_Item_Debuff, "Audio.SE.Item.Debuff")
#pragma endregion

#pragma region SE_UI
        UE_DEFINE_GAMEPLAY_TAG(SE_UI_SlotChange, "Audio.SE.UI.SlotChange")
        UE_DEFINE_GAMEPLAY_TAG(SE_UI_Click, "Audio.SE.UI.Click")
#pragma endregion

#pragma endregion // SE
}