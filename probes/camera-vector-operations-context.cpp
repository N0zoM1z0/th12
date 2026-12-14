#include "CameraVectorOperations.hpp"

extern "C" CameraVector *__stdcall CameraVectorOperationsProbe(int operation,
    CameraVector *result, const CameraVector *first, const CameraVector *second, float x, float y, float z)
{
    switch (operation)
    {
    case 0: return AddCameraVectors(result, first, second);
    case 1: return DivideCameraVector(result, first, x);
    case 2: result->x = CameraVectorLengthSquared(first); break;
    case 3: SetCameraVectorComponents(result, x, y, z); break;
    case 4: AccumulateCameraVector(result, first); break;
    default: MultiplyCameraVectorInPlace(result, x); break;
    }
    return result;
}
