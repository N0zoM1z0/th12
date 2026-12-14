#include "SecondaryPositionAccess.hpp"

extern "C" CameraVector *__stdcall SecondaryPositionAccessProbe(int operation,
    SecondaryReferenceStateView *references, SecondaryActorConstructionView *actor,
    CameraVector *result, const CameraVector *first, const CameraVector *second)
{
    if (operation == 0) return GetSecondaryReferencePosition(references);
    if (operation == 1) return GetSecondaryActorWorldPosition(actor);
    SubtractCameraVectors(result, first, second);
    return result;
}
