#include "SecondaryMotion.hpp"
#include "AngleMath.hpp"

void __stdcall AdvanceSecondaryMotion(SecondaryMotionView *self)
{
    if (!(self->flags & 1))
    {
        reinterpret_cast<SecondaryMotionPair *>(&self->velocity)->SetPolar(
            self->angle, self->speed);
        self->velocity.z = 0.0f;
        return;
    }
    self->radius = self->radialVelocity + self->radius;
    self->angle = NormalizeAngle(NormalizeAngle(self->speed + self->angle));
}

void __stdcall ComposeSecondaryMotion(SecondaryMotionView *self)
{
    if (!(self->flags & 1))
    {
        self->position.x = self->velocity.x + self->position.x;
        self->position.y = self->velocity.y + self->position.y;
        self->position.z = self->velocity.z + self->position.z;
        QuantizeSecondaryMotionPosition(self);
        return;
    }
    SecondaryMotionPair offset;
    if (!(self->flags & 2))
        offset.SetPolar(self->angle, self->radius);
    else
    {
        SecondaryMotionPair local;
        local.SetPolar(NormalizeAngle(NormalizeAngle(
            SecondaryMotionAngleDifference(self->angle, self->tilt))), self->radius);
        local.x = self->ellipseRatio * local.x;
        RotateSecondaryMotionPair(&offset, &local, self->tilt);
    }
    CameraVector position = { self->velocity.x + offset.x,
        self->velocity.y + offset.y, static_cast<float>(self->velocity.z + 0.0) };
    self->position = position;
    QuantizeSecondaryMotionPosition(self);
}

void __stdcall RecomposeSecondaryMotion(SecondaryMotionView *self)
{
    if (self->flags & 1)
    {
        SecondaryMotionPair offset;
        if (!(self->flags & 2))
            offset.SetPolar(self->angle, self->radius);
        else
        {
            SecondaryMotionPair local;
            local.SetPolar(NormalizeAngle(NormalizeAngle(
                SecondaryMotionAngleDifference(self->angle, self->tilt))), self->radius);
            local.x = self->ellipseRatio * local.x;
            RotateSecondaryMotionPair(&offset, &local, self->tilt);
        }
        const CameraVector &center = self->velocity;
        CameraVector position = { center.x + offset.x,
            center.y + offset.y, static_cast<float>(center.z + 0.0) };
        self->position = position;
    }
    QuantizeSecondaryMotionPosition(self);
}
