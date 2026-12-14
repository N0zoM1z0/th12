#include "SecondaryPositionAccess.hpp"

typedef char ActorWorldPositionOffset[(offsetof(SecondaryActorConstructionView, state) +
    offsetof(SecondaryActorConstructionState, world) + offsetof(SecondaryConstructionMotion, position) == 0x1074) ? 1 : -1];

CameraVector *__stdcall GetSecondaryReferencePosition(SecondaryReferenceStateView *self)
{
    return &self->position;
}

CameraVector *__stdcall GetSecondaryActorWorldPosition(SecondaryActorConstructionView *self)
{
    return &self->state.world.position;
}

CameraVector *__stdcall SubtractCameraVectors(CameraVector *result, const CameraVector *first, const CameraVector *second)
{
    result->x = first->x - second->x;
    result->y = first->y - second->y;
    result->z = first->z - second->z;
    return result;
}
