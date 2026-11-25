#include "AnimationVmEvents.hpp"

namespace
{
__forceinline void Notify(AnimationEventVmView *vm, short event)
{
    AnimationVmEventCallback callback = vm->callback;
    if (callback)
        callback(vm, event);
    vm->event = event;
}
}

void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event)
{
    AnimationEventVmView *vm = reinterpret_cast<AnimationEventVmView *>(
        FindAnimationVmById(g_RenderBatch, id));
    if (vm)
    {
        Notify(vm, event);
        if (!vm->marker018)
            for (AnimationEventNodeView *node = vm->related; node; node = node->next)
            {
                AnimationEventVmView *child = node->vm;
                Notify(child, event);
            }
    }
}

void __stdcall SignalAndExecuteAnimationEvent(AnimationVmId id, short event)
{
    AnimationEventVmView *vm = reinterpret_cast<AnimationEventVmView *>(
        FindAnimationVmById(g_RenderBatch, id));
    if (vm)
    {
        Notify(vm, event);
        ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
        if (!vm->marker018)
            for (AnimationEventNodeView *node = vm->related; node; node = node->next)
            {
                AnimationEventVmView *child = node->vm;
                Notify(child, event);
                ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(node->vm));
            }
    }
}
