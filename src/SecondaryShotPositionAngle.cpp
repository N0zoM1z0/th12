#include "SecondaryShotPositionAngle.hpp"
#include "CameraVector.hpp"
#include <math.h>

float __stdcall SecondaryShotPositionAngle(const CameraVector *origin,
    const CameraVector *target)
{
    float dy = target->y - origin->y;
    float dx = target->x - origin->x;
    double angle = atan2(static_cast<double>(dy), static_cast<double>(dx));
    return static_cast<float>(angle);
}
