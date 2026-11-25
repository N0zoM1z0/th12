#include "AnimationVmBindings.hpp"

AnimationVmView *__stdcall ClearMissingAnimationId(unsigned int *id)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(*id));
    if (!vm) *id = 0;
    return vm;
}

int __stdcall ValidateSecondaryAnimationId(unsigned int *id)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(*id));
    if (!vm) *id = 0;
    return vm != 0;
}

void __stdcall ReleaseSecondaryAnimation(AnimationVmId id)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (vm)
    {
        AnimationBindingVmView *bound = reinterpret_cast<AnimationBindingVmView *>(vm);
        bound->flags |= 0x10000000;
        if (!bound->marker018)
            for (AnimationBindingNodeView *node = bound->related; node; node = node->next)
                node->vm->flags |= 0x10000000;
    }
}
