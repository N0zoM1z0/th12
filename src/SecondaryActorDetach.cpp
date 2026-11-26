#include "SecondaryActorLifetime.hpp"

void __stdcall DetachSecondaryActor(SecondaryActorConstructionView *self)
{
    SecondaryMasterView *master = g_SecondaryMaster;
    SecondaryConstructionNode *node = &self->state.node;
    if (reinterpret_cast<void *>(master->first) == node)
        master->first = reinterpret_cast<SecondaryMasterActorNodeView *>(self->state.node.next);
    if (reinterpret_cast<void *>(master->last) == node)
        master->last = reinterpret_cast<SecondaryMasterActorNodeView *>(self->state.node.previous);
    if (node->next) node->next->previous = node->previous;
    if (node->previous) node->previous->next = node->next;
    node->next = 0;
    node->previous = 0;
    --master->count;
}
