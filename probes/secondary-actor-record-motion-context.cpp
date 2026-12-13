#include "SecondaryActorRecordTransforms.hpp"

extern "C" int __stdcall SecondaryRecordMotionProbe(SecondaryActorConstructionState *state)
{
    return AdjustSecondaryRecordMotion(state);
}
