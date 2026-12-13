#include "SecondaryActorRecordTransforms.hpp"

extern "C" int __stdcall SecondaryRecordTransformsProbe(SecondaryActorConstructionState *state)
{
    return TransformSecondaryRecordsInMesh(state);
}
