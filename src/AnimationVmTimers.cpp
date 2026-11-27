#include "AnimationVmTimers.hpp"
#include "StageSceneDrawing.hpp"

void __stdcall ResetAnimationVectorTweenTime(AnimationVectorTweenTimeView *self)
{
    StageTimerView &time = self->time;
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
    time.current = 0;
    time.previous = -1;
    time.fraction = 0.0f;
}

void __stdcall SubtractStageTimerFrames(StageTimerView *self, int frames)
{
    // Native NEG wraps in 32 bits before the signed integer-to-float conversion.
    int offset = static_cast<int>(0u - static_cast<unsigned int>(frames));
    AddStageTimerOffset(self, static_cast<float>(offset));
}
