// Actual event service with independent inputs; never executed.
#include "AnimationVmEvents.hpp"
void __cdecl ReleaseSecondaryOptions();
extern "C" int __stdcall AnimationVmEventsProbe(int kind, AnimationVmId id, short event, RenderBatchView *renderer);
extern "C" int __stdcall SecondaryOptionReleaseProbe(int kind, AnimationVmId id, short event, RenderBatchView *renderer)
{
    if (kind == 9) { ReleaseSecondaryOptions(); return 0; }
    return AnimationVmEventsProbe(kind, id, event, renderer);
}
