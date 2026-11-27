#include "AnimationVmTimers.hpp"

// Independent real inputs; the diagnostic address-anchor image is not runnable.
extern "C" void __stdcall AnimationVmTimersProbe(int operation,
    AnimationVectorTweenTimeView *tween, StageTimerView *timer, int frames)
{
    switch (operation)
    {
    case 0: ResetAnimationVectorTweenTime(tween); break;
    case 1: SubtractStageTimerFrames(timer, frames); break;
    }
}
