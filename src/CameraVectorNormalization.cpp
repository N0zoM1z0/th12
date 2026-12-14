#include "CameraVectorNormalization.hpp"
#include <Windows.h>

extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *, const CameraVector *);

void __stdcall NormalizeAndScaleCameraVector(CameraVector *result,
    const CameraVector *source, float factor)
{
    D3DXVec3Normalize(result, source);
    result->x *= factor;
    result->y *= factor;
    result->z *= factor;
}

float __stdcall GetCameraVectorZ(const CameraVector *source)
{
    return source->z;
}
