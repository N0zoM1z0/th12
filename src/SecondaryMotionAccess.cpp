#include "SecondaryMotionAccess.hpp"

float __stdcall GetSecondaryMotionSpeed(const SecondaryMotionView *self)
{
    return self->speed;
}

float *__stdcall GetSecondaryMotionAngleAddress(SecondaryMotionView *self)
{
    return &self->angle;
}

void __stdcall CopySecondaryMotionVelocity(SecondaryMotionView *self, const CameraVector *value)
{
    self->velocity = *value;
}
