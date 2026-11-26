#include "SecondaryMotion.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

void SecondaryMotionPair::SetPolar(float angle, float magnitude)
{
    // Native FSINCOS multiplies before rounding to the stored float pair.
    x = static_cast<float>(cos(static_cast<double>(angle)) * magnitude);
    y = static_cast<float>(sin(static_cast<double>(angle)) * magnitude);
}
