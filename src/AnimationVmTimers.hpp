#pragma once
#include "StageScript.hpp"

// Physical prefix shared by the VM's three-component tween layouts.
struct AnimationVectorTweenTimeView
{
    unsigned char values[0x30];
    StageTimerView time;
};
typedef char AnimationVectorTweenTimeOffset[
    (offsetof(AnimationVectorTweenTimeView, time) == 0x30) ? 1 : -1];

void __stdcall ResetAnimationVectorTweenTime(AnimationVectorTweenTimeView *self);
void __stdcall SubtractStageTimerFrames(StageTimerView *self, int frames);
