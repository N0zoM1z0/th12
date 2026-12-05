#include "AnimationVmDirectEvent.hpp"
#include "AnimationVmEvents.hpp"

void __stdcall NotifyAnimationVmDirectEvent(AnimationEventVmView *vm, short event)
{
    AnimationVmEventCallback callback = vm->callback;
    if (callback)
        callback(vm, event);
    vm->event = event;
}
