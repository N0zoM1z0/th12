// Actual event service with its independent inputs; never executed.
#include "AnimationVmEvents.hpp"
void __cdecl ReleaseAsciiTransition();
extern "C" int __stdcall AnimationVmEventsProbe(int kind, AnimationVmId id, short event, RenderBatchView *renderer);
extern "C" int __stdcall AsciiTransitionReleaseProbe(int kind, AnimationVmId id, short event, RenderBatchView *renderer)
{
    if (kind == 9) { ReleaseAsciiTransition(); return 0; }
    return AnimationVmEventsProbe(kind, id, event, renderer);
}
