#include "SecondaryTrailEffect.hpp"
#include <math.h>
#pragma intrinsic(sin,cos)

void SecondaryTrailPoint::Set(float angle,float radius)
{
    x=static_cast<float>(cos(static_cast<double>(angle))*radius);
    y=static_cast<float>(sin(static_cast<double>(angle))*radius);
}
