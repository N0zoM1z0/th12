#include "ReplayMenuExit.hpp"
#include "AnimationVmEvents.hpp"

void __stdcall CloseReplayMenuAnimations(SessionReplayOwnerView *self)
{
    ReplayPauseStateFieldsView &fields=*reinterpret_cast<ReplayPauseStateFieldsView *>(self);
    fields.mode=19;
    self->firstTime.SetFrame(-1);
    SignalSecondaryAnimationEvent(fields.backgroundId,1);
    SignalSecondaryAnimationEvent(fields.menuId,1);
    g_AnimationTimeScale=fields.savedTimeScale;
}
