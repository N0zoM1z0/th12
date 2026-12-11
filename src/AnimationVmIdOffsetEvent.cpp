#include "AnimationVmIdOffsetEvent.hpp"

void __stdcall SignalAnimationOffsetEvent(int event, const AnimationVmId *id)
{
    SignalSecondaryAnimationEvent(*id, static_cast<short>(event + 7));
}
