#include "ReplayPauseStates.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "MainRuntimeMode.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"
#include "InputBackend.hpp"

// Dynamic owner, script, selection and runtime inputs; diagnostic image only.
extern "C" unsigned int __stdcall ReplayPauseStatesProbe(SessionReplayOwnerView *self,
    unsigned int *id,int script,MenuSelectionView *selection,int value,int operation)
{
    switch(operation)
    {
    case 0:UpdateReplayMenuModes1To11(self);break;
    case 1:return FindSecondaryAnimationByScript(id,script).value;
    case 2:MoveMenuSelection(selection,value);break;
    case 3:PushMenuSelection(selection);break;
    case 4:PopMenuSelection(selection);break;
    case 5:return SelectMenuItem(&selection->position,value);
    case 6:QueueMenuSound(value);break;
    // Other owners pass independent timers, and the full program takes the
    // input global's address.
    case 7:SetStageTimer(reinterpret_cast<StageTimerView *>(id),script);break;
    case 8:return reinterpret_cast<unsigned int>(&g_InputState);
    default:SetNextRuntimeMode(&g_MainRuntime,value);break;
    }
    return 0;
}
