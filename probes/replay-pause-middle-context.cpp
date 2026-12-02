#include "ReplayPauseStates.hpp"
#include "ReplayMenuScore.hpp"
#include "ReplayMenuExit.hpp"

// Dynamic menu receiver and actual standalone dependencies. Never execute.
extern "C" void __stdcall ReplayPauseMiddleProbe(SessionReplayOwnerView *self,int operation)
{
    if(operation==1)InitializeReplayMenuScore(self);
    else if(operation==2)CloseReplayMenuAnimations(self);
    else UpdateReplayMenuModes12To19(self);
}
