#include "CameraVectorNormalization.hpp"

extern "C" float __stdcall CameraVectorNormalizationProbe(int operation,
    CameraVector *result, const CameraVector *source, float factor)
{
    if (operation == 0)
        NormalizeAndScaleCameraVector(result, source, factor);
    return GetCameraVectorZ(source);
}
