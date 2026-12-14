#include "CameraVectorOperations.hpp"

CameraVector *__stdcall AddCameraVectors(CameraVector *result, const CameraVector *first, const CameraVector *second)
{
    result->x = first->x + second->x;
    result->y = first->y + second->y;
    result->z = first->z + second->z;
    return result;
}

CameraVector *__stdcall DivideCameraVector(CameraVector *result, const CameraVector *source, float divisor)
{
    divisor = 1.0f / divisor;
    result->x = source->x * divisor;
    result->y = source->y * divisor;
    result->z = source->z * divisor;
    return result;
}

float __stdcall CameraVectorLengthSquared(const CameraVector *source)
{
    float result = source->x * source->x + source->y * source->y + source->z * source->z;
    return result;
}

void __stdcall SetCameraVectorComponents(CameraVector *result, float x, float y, float z)
{
    result->x = x;
    result->y = y;
    result->z = z;
}

void __stdcall AccumulateCameraVector(CameraVector *result, const CameraVector *source)
{
    result->x = source->x + result->x;
    result->y = source->y + result->y;
    result->z = source->z + result->z;
}

void __stdcall MultiplyCameraVectorInPlace(CameraVector *result, float factor)
{
    result->x *= factor;
    result->y *= factor;
    result->z *= factor;
}
