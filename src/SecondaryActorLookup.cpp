#include "SecondaryActorLookup.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"

int __fastcall SecondaryActorIdExists(unsigned int id)
{
    if (!id) return 0;
    for (SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
         node; node = node->next)
    {
        SecondaryActorConstructionView *actor =
            reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
        if (actor->unknown27b4 == id) return 1;
    }
    return 0;
}

SecondaryActorConstructionView *__fastcall FindSecondaryActorById(unsigned int id)
{
    if (!id) return 0;
    SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
    for (; node; node = node->next)
    {
        SecondaryActorConstructionView *actor =
            reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
        if (actor->unknown27b4 == id) break;
    }
    return node ? reinterpret_cast<SecondaryActorConstructionView *>(node->actor) : 0;
}
