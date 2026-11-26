#pragma once
#include "CameraVector.hpp"
#include <stddef.h>

// Independent physical view of the 34h motion record used by actor and
// projectile callers. Nominal original class identity remains unknown.
struct SecondaryMotionView
{
    CameraVector position, velocity;
    float speed, angle, radius, radialVelocity, tilt, ellipseRatio;
    unsigned int flags;
};
struct SecondaryMotionPair
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};
typedef char SecondaryMotionSize[(sizeof(SecondaryMotionView) == 0x34) ? 1 : -1];
typedef char SecondaryMotionFlags[(offsetof(SecondaryMotionView, flags) == 0x30) ? 1 : -1];
typedef char SecondaryMotionPairSize[(sizeof(SecondaryMotionPair) == 8) ? 1 : -1];

void __stdcall AdvanceSecondaryMotion(SecondaryMotionView *self);
void __stdcall ComposeSecondaryMotion(SecondaryMotionView *self);
void __stdcall RecomposeSecondaryMotion(SecondaryMotionView *self);
void __stdcall QuantizeSecondaryMotionPosition(SecondaryMotionView *self);
void __stdcall RotateSecondaryMotionPair(SecondaryMotionPair *output,
    const SecondaryMotionPair *input, float angle);
float __stdcall SecondaryMotionAngleDifference(float target, float current);
