#include "AnimationVmFixedEvents.hpp"

void __stdcall NotifyAnimationVmEvent2(AnimationEventVmView *vm)
{
    if (vm->callback)
    {
        vm->callback(vm, 2);
        vm->event = 2;
    }
    else
        vm->event = 2;
}

void __stdcall NotifyAnimationVmEvent3(AnimationEventVmView *vm)
{
    if (vm->callback)
    {
        vm->callback(vm, 3);
        vm->event = 3;
    }
    else
        vm->event = 3;
}
