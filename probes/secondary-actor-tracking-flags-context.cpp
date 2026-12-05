#include "SecondaryActorTrackingFlags.hpp"

// The reviewed caller fetches an actor pointer before the predicate. This
// bounded probe supplies independently indexed pointers, not that whole caller.
extern "C" int __stdcall SecondaryActorTrackingFlagsProbe(
    const SecondaryActorConstructionView *const *actors, int index)
{
    return SecondaryActorHasTrackingExclusionFlags(actors[index]);
}
