#include "SecondaryDropMath.hpp"
#include <math.h>

void SecondaryDropEllipse::Set(float angle,float width,float height)
{
    x=static_cast<float>(cos(static_cast<double>(angle))*width);
    y=static_cast<float>(sin(static_cast<double>(angle))*height);
}
void SecondaryItemVelocity::Set(float angle,float speed)
{
    x=static_cast<float>(cos(static_cast<double>(angle))*speed);
    y=static_cast<float>(sin(static_cast<double>(angle))*speed);
}
