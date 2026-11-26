#include "SecondaryActorLifetime.hpp"

SecondaryActorConstructionView::~SecondaryActorConstructionView()
{
    DetachSecondaryActor(this);
    if (state.flags & 0x400000)
    {
        SecondaryActorConstructionView **slots = reinterpret_cast<SecondaryActorConstructionView **>(
            &g_SecondaryMaster->slot01c);
        slots[state.index] = 0;
    }
    AnimationBindingListsView *lists = reinterpret_cast<AnimationBindingListsView *>(g_RenderBatch);
    for (int i = 0; i < 16; ++i)
    {
        unsigned int id = state.animationIds[i];
        AnimationBindingVmView *vm = 0;
        if (id)
        {
            for (AnimationBindingNodeView *node = lists->first; node; node = node->next)
                if (node->vm->id == id) { vm = node->vm; break; }
            if (!vm)
                for (AnimationBindingNodeView *node = lists->second; node; node = node->next)
                    if (node->vm->id == id) { vm = node->vm; break; }
            if (vm)
            {
                vm->flags |= 0x10000000;
                if (!vm->marker018)
                    for (AnimationBindingNodeView *node = vm->related; node; node = node->next)
                        node->vm->flags |= 0x10000000;
            }
        }
        state.animationIds[i] = 0;
    }
    SecondaryActorReferencesView *references = g_SecondaryActorReferences;
    if (references)
    {
        if (references->tracked == this)
        {
            references->tracked = 0;
            references->trackingLocked = 0;
        }
        for (int i = 0; i < 256; ++i)
            if (references->records[i].actor == this)
                references->records[i].actor = 0;
    }
    if (state.mesh) delete state.mesh;
    state.mesh = 0;
}
