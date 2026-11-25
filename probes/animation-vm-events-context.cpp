#include "AnimationVmEvents.hpp"

// Independent actual event and lookup inputs. This address-anchor image is
// diagnostic only and supplies no original VM interpreter implementation.
extern "C" int __stdcall AnimationVmEventsProbe(int kind, AnimationVmId id,
    short event, RenderBatchView *renderer)
{
    if (kind == 0) SignalSecondaryAnimationEvent(id, event);
    else if (kind == 1) SignalAndExecuteAnimationEvent(id, event);
    else return reinterpret_cast<int>(FindAnimationVmById(renderer, id));
    return 0;
}
