#include "AnimationVmIdOffsetEvent.hpp"

// Preserve the real independent notify and renderer lookup inputs.
extern "C" int __stdcall AnimationVmIdOffsetEventProbe(int operation, int event,
    const AnimationVmId *id, RenderBatchView *renderer)
{
    if (operation == 0) SignalAnimationOffsetEvent(event, id);
    else if (operation == 1) SignalSecondaryAnimationEvent(*id, static_cast<short>(event));
    else return reinterpret_cast<int>(FindAnimationVmById(renderer, *id));
    return 0;
}
