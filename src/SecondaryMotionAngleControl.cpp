#include "SecondaryMotionAngleControl.hpp"
#include "AngleMath.hpp"

void __stdcall AddSecondaryMotionAngle(SecondaryMotionView *self, float delta)
{
    double previous = self->angle;
    delta = static_cast<float>(previous + delta);
    self->angle = NormalizeAngle(delta);
}
