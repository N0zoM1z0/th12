#include "ReplayPauseStates.hpp"
#include "ReplayMenuScore.hpp"
#include "ReplayMenuExit.hpp"

// Independent actual menu receiver; this comparison image never executes.
extern "C" void __stdcall ReplayPauseFinalProbe(SessionReplayOwnerView *self,int operation)
{
    if(operation==1)InitializeReplayMenuScore(self);
    else if(operation==2)CloseReplayMenuAnimations(self);
    else UpdateReplayMenuModes20To26(self);
}
