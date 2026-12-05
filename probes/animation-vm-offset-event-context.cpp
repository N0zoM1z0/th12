#include "AnimationVmOffsetEvent.hpp"
#include "AnimationVmEvents.hpp"

// The native caller at 42631Ch supplies its existing VM and selector zero.
// Keep the selector independent so the complete general owner is retained.
extern "C" void __stdcall AnimationVmOffsetEventProbe(
    AnimationEventVmView *vm, int selector)
{
    NotifyAnimationVmOffsetEvent(vm, selector);
}
