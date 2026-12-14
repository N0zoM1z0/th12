#pragma once
#include "SecondaryMotion.hpp"

// Independently emitted accessors for the established physical motion record.
// The nominal original class and standalone call sites are unverified.
float __stdcall GetSecondaryMotionSpeed(const SecondaryMotionView *self);
float *__stdcall GetSecondaryMotionAngleAddress(SecondaryMotionView *self);
void __stdcall CopySecondaryMotionVelocity(SecondaryMotionView *self, const CameraVector *value);

typedef char SecondaryMotionAccessLayout[(offsetof(SecondaryMotionView, velocity) == 0xc &&
    offsetof(SecondaryMotionView, speed) == 0x18 &&
    offsetof(SecondaryMotionView, angle) == 0x1c) ? 1 : -1];
