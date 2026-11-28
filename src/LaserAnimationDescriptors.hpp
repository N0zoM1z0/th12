#pragma once
#include "AnimationVmExecutionState.hpp"

// Observed 0D0h row: one script index and seventeen triples of sprite indices.
// The canonical array's complete row count/data owner remains under review.
struct LaserAnimationDescriptorView
{
    int script;
    int sprites[17][3];
};
extern LaserAnimationDescriptorView g_LaserAnimationDescriptors[];

int __fastcall SelectLaserLineSprite(AnimationVmExecutionView *vm, int sprite);
int __fastcall SelectLaserCurveSprite(AnimationVmExecutionView *vm, int sprite);
typedef char LaserAnimationDescriptorLayout[(
    sizeof(LaserAnimationDescriptorView) == 0xd0 &&
    offsetof(LaserAnimationDescriptorView, sprites) == 4) ? 1 : -1];
