#include "SecondaryActorTrackingFlags.hpp"
#include "SecondaryActorConstruction.hpp"

int __stdcall SecondaryActorHasTrackingExclusionFlags(
    const SecondaryActorConstructionView *actor)
{
    unsigned int flags = actor->state.flags;
    if ((flags & 0x21) || (flags & 0x6000000))
        return 1;
    return 0;
}
