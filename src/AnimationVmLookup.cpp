#include "AnimationVmBindings.hpp"

AnimationVmView *__stdcall FindAnimationVmById(RenderBatchView *renderer, AnimationVmId id)
{
    if (!id.value)
        return 0;
    AnimationBindingListsView *lists = reinterpret_cast<AnimationBindingListsView *>(renderer);
    for (AnimationBindingNodeView *node = lists->first; node; node = node->next)
        if (node->vm->id == id.value)
            return reinterpret_cast<AnimationVmView *>(node->vm);
    for (AnimationBindingNodeView *node = lists->second; node; node = node->next)
        if (node->vm->id == id.value)
            return reinterpret_cast<AnimationVmView *>(node->vm);
    return 0;
}
