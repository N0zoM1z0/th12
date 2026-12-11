#include "SecondaryPairAngleCopies.hpp"
#include "SecondaryMotion.hpp"

// Dynamic typed inputs; no claim about the original caller.
extern "C" float __stdcall SecondaryPairAngle439380Probe(
    const SecondaryMotionPair *pairs, int index)
{
    return SecondaryPairAngle439380(&pairs[index]);
}
