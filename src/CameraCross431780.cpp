#include "CameraCross431780.hpp"

CameraVector *__stdcall CameraCross431780(CameraVector *output,
    const CameraVector *left, const CameraVector *right)
{
    CameraVector result;
    result.x = left->y * right->z - left->z * right->y;
    result.y = right->x * left->z - left->x * right->z;
    result.z = right->y * left->x - right->x * left->y;
    *output = result;
    return output;
}
