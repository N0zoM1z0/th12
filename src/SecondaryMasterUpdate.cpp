#include "SecondaryMasterScheduling.hpp"

int __stdcall UpdateSecondaryMasterActors(SecondaryMasterView *master)
{
    SecondaryMasterActorNodeView *node = master->first;
    while (node)
    {
        SecondaryMasterActorNodeView *next = node->next;
        SecondaryMasterTickActorView *actor =
            static_cast<SecondaryMasterTickActorView *>(node->actor);
        if (!actor->state.bits.destroyRequested &&
            !UpdateSecondaryActorState(&actor->state))
            static_cast<SecondaryMasterTickActorView *>(node->actor)->state.flags &= ~0x00020000u;
        else if (node->actor)
            delete node->actor;
        node = next;
    }
    AdvanceStageTimer(&master->time);
    return 1;
}
