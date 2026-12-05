#include "SecondaryActorPairLength.hpp"
#include "SecondaryMotion.hpp"
#include <math.h>

float __stdcall SecondaryActorPairLength(const SecondaryMotionPair *pair)
{
    double y = pair->y;
    double x = pair->x;
    float squared = static_cast<float>(x * x + y * y);
    double length = sqrt(static_cast<double>(squared));
    return static_cast<float>(length);
}
