#include "SecondaryActorStateTrackingFlags.hpp"

extern "C" int __stdcall SecondaryActorStateTrackingFlagsProbe(
    const SecondaryActorConstructionState *const *states, int index)
{
    return SecondaryActorStateHasTrackingExclusionFlags(states[index]);
}
