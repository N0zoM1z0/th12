#include "ReplayPauseStates.hpp"
#include "ReplayMenuScore.hpp"
#include "ReplayMenuExit.hpp"
#include "InputBackend.hpp"
#include "StageTween.hpp"
#include "MainRuntimeMode.hpp"

// Dynamic menu receiver and actual standalone dependencies. Never execute.
extern "C" unsigned int __stdcall ReplayPauseMiddleProbe(SessionReplayOwnerView *self,int operation,
    StageTimerView *timer,int frame)
{
    if(operation==1)InitializeReplayMenuScore(self);
    else if(operation==2)CloseReplayMenuAnimations(self);
    // Other owners pass independent timers, and the full program takes the
    // input global's address.
    else if(operation==3)SetStageTimer(timer,frame);
    else if(operation==4)return reinterpret_cast<unsigned int>(&g_InputState);
    else if(operation==5)return reinterpret_cast<SecondaryDebugSelectionView *>(timer)
        ->SelectMenuItem(frame);
    else if(operation==6)SetNextRuntimeMode(reinterpret_cast<MainRuntimeView *>(timer),frame);
    else UpdateReplayMenuModes12To19(self);
    return 0;
}
