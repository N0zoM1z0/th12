#include "SecondaryPairAngleCopies.hpp"
#include "SecondaryMotion.hpp"
#include <math.h>

float __stdcall SecondaryPairAngle4088F0(const SecondaryMotionPair *pair)
{
    double y = pair->y;
    double x = pair->x;
    double angle = atan2(y, x);
    return static_cast<float>(angle);
}

float __stdcall SecondaryPairAngle439380(const SecondaryMotionPair *pair)
{
    double y = pair->y;
    double x = pair->x;
    double angle = atan2(y, x);
    return static_cast<float>(angle);
}

float *__stdcall StoreSecondaryPairAngle4393A0(float *output,
    const SecondaryMotionPair *pair)
{
    double y = pair->y;
    double x = pair->x;
    double angle = atan2(y, x);
    *output = static_cast<float>(angle);
    return output;
}
