#pragma once
#include "AnimationVmBindings.hpp"

// Cleanup prefix only, not a claim about the original complete allocation.
struct VmBindingBlockView
{
    ~VmBindingBlockView();
    int count;
    unsigned int unknown004;
    unsigned int *ids;
    void *storage00c, *storage010, *storage014;
};
typedef char BindingBlockIdsOffset[(offsetof(VmBindingBlockView, ids) == 8) ? 1 : -1];

// This owner reloads the renderer for its second-list access, as native does.
static __forceinline AnimationBindingVmView *FindVmForBinding(unsigned int id)
{
    AnimationBindingListsView *lists = reinterpret_cast<AnimationBindingListsView *>(g_RenderBatch);
    for (AnimationBindingNodeView *node = lists->first; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    lists = reinterpret_cast<AnimationBindingListsView *>(g_RenderBatch);
    for (AnimationBindingNodeView *node = lists->second; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    return 0;
}
