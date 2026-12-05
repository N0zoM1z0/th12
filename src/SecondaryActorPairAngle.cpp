#include "SecondaryActorPairAngle.hpp"
#include "SecondaryMotion.hpp"
#include <math.h>

float __stdcall SecondaryActorPairAngle(const SecondaryMotionPair *pair)
{
    double y = pair->y;
    double x = pair->x;
    double angle = atan2(y, x);
    return static_cast<float>(angle);
}
