#include "SecondaryMotionControls.hpp"

void __stdcall SetSecondaryMotionRadialVelocity(SecondaryMotionView *self, float value)
{
    self->radialVelocity = value;
}

void __stdcall SetSecondaryMotionRadius(SecondaryMotionView *self, float value)
{
    self->radius = value;
}

void __stdcall EnableSecondaryMotionRadialMode(SecondaryMotionView *self)
{
    self->flags |= 1u;
}

void __stdcall SetSecondaryMotionSpeed(SecondaryMotionView *self, float value)
{
    self->speed = value;
}

void __stdcall AddSecondaryMotionRadius(SecondaryMotionView *self, float value)
{
    self->radius += value;
}
