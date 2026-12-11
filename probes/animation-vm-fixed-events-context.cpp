#include "AnimationVmFixedEvents.hpp"

// Both wrappers occur in the same native 00425C20 owner. Keep the VM
// live across the selected event call, as in the native state transition.
extern "C" short __stdcall AnimationVmFixedEventsProbe(AnimationEventVmView *vm, int notify3)
{
    if (notify3) NotifyAnimationVmEvent3(vm);
    else NotifyAnimationVmEvent2(vm);
    return vm->event;
}
