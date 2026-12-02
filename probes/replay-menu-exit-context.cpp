#include "ReplayMenuExit.hpp"

// Independent captured owner; never run this comparison image.
extern "C" void __stdcall ReplayMenuExitProbe(SessionReplayOwnerView *self,int operation)
{
    if(operation==0)CloseReplayMenuAnimations(self);
}
