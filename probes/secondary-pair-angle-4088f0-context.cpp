#include "SecondaryPairAngleCopies.hpp"
#include "SecondaryMotion.hpp"

// Dynamic typed inputs; no claim about the original caller.
extern "C" float __stdcall SecondaryPairAngle4088F0Probe(
    const SecondaryMotionPair *pairs, int index)
{
    return SecondaryPairAngle4088F0(&pairs[index]);
}
