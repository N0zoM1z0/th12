#include "SecondaryActorPairAngle.hpp"
#include "SecondaryMotion.hpp"

// Bounded independent XY inputs, not a claim about an original caller.
extern "C" float __stdcall SecondaryActorPairAngleProbe(
    const SecondaryMotionPair *pairs, int index)
{
    return SecondaryActorPairAngle(&pairs[index]);
}
