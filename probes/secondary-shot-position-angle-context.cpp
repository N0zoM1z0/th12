#include "SecondaryShotPositionAngle.hpp"
#include "SecondaryShots.hpp"

// 0043A579 passes shot motion.position and actor world.position.
extern "C" float __stdcall SecondaryShotPositionAngleProbe(
    const SecondaryShotView *shot, const SecondaryActorConstructionView *actor)
{
    return SecondaryShotPositionAngle(&shot->motion.position,
        &actor->state.world.position);
}
