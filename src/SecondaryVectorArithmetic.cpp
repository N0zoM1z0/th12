#include "SecondaryVectorArithmetic.hpp"

CameraVector *__stdcall ScaleCameraVector(CameraVector *result, const CameraVector *source, float factor)
{
    result->x = source->x * factor;
    result->y = source->y * factor;
    result->z = source->z * factor;
    return result;
}

float __stdcall SecondaryMotionPairLengthSquared(const SecondaryMotionPair *self)
{
    float result = self->x * self->x + self->y * self->y;
    return result;
}
