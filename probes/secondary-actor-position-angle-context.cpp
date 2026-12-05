#include "SecondaryActorPositionAngle.hpp"
#include "SecondaryActorConstruction.hpp"

// The reviewed caller derives target from actor+1074h and origin from its
// own position field. Keep that actual actor member access in the probe.
extern "C" float __stdcall SecondaryActorPositionAngleProbe(
    const CameraVector *origin, const SecondaryActorConstructionView *actor)
{
    return SecondaryActorPositionAngle(origin, &actor->state.world.position);
}
