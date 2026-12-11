#include "SecondaryShotMath.hpp"
#include "SecondaryMotion.hpp"
#include <math.h>

float __stdcall SecondaryShotPairLength(const SecondaryMotionPair *pair)
{
    double y = pair->y;
    double x = pair->x;
    float squared = static_cast<float>(x * x + y * y);
    double length = sqrt(static_cast<double>(squared));
    return static_cast<float>(length);
}

float __stdcall SecondaryShotVelocityLength(const SecondaryMotionView *motion)
{
    double y = motion->velocity.y;
    double x = motion->velocity.x;
    float squared = static_cast<float>(x * x + y * y);
    double length = sqrt(static_cast<double>(squared));
    return static_cast<float>(length);
}

float __stdcall SecondaryShotPairAngle(const SecondaryMotionPair *pair)
{
    double y = pair->y;
    double x = pair->x;
    double angle = atan2(y, x);
    return static_cast<float>(angle);
}
