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

void __stdcall SetSecondaryMotionVelocityVector(SecondaryMotionView *self, const CameraVector *value)
{
    self->velocity = *value;
}

void __stdcall ClearSecondaryMotionPolarFlags(SecondaryMotionView *self)
{
    self->flags &= ~3u;
}
