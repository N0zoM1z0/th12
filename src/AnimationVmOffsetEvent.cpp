#include "AnimationVmOffsetEvent.hpp"
#include "AnimationVmEvents.hpp"

void __stdcall NotifyAnimationVmOffsetEvent(AnimationEventVmView *vm, int selector)
{
    short event = static_cast<short>(static_cast<unsigned int>(selector) + 7u);
    AnimationVmEventCallback callback = vm->callback;
    if (callback)
        callback(vm, event);
    vm->event = event;
}
