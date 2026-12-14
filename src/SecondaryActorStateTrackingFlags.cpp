#include "SecondaryActorStateTrackingFlags.hpp"
#include "SecondaryActorConstruction.hpp"

int __stdcall SecondaryActorStateHasTrackingExclusionFlags(const SecondaryActorConstructionState *self)
{
    unsigned int flags = self->flags;
    if ((flags & 0x21) || (flags & 0x6000000))
        return 1;
    return 0;
}
