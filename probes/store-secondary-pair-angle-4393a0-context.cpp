#include "SecondaryPairAngleCopies.hpp"
#include "SecondaryMotion.hpp"

// Dynamic typed inputs; no claim about the original caller.
extern "C" float * __stdcall StoreSecondaryPairAngle4393A0Probe(
    float *outputs, const SecondaryMotionPair *pairs, int index)
{
    return StoreSecondaryPairAngle4393A0(&outputs[index], &pairs[index]);
}
