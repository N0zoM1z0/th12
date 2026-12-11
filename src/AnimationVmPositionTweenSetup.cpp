#include "AnimationVmPositionTweenSetup.hpp"
#include <string.h>

void __stdcall ConfigureAnimationPositionTween(AnimationVmExecutionView *vm,
    int duration, unsigned char mode, const CameraVector *initial, const CameraVector *target)
{
    StageVectorTween &tween = vm->positionTween;
    tween.duration = duration;
    memcpy(&tween.control1, &g_AnimationExternalVector, sizeof(CameraVector));
    memcpy(&tween.control2, &g_AnimationExternalVector, sizeof(CameraVector));
    tween.mode = mode;
    tween.initial = *initial;
    tween.target = *target;
    if (!(tween.time.flags & 1))
    {
        tween.time.fraction = 0.0f;
        tween.time.current = 0;
        tween.time.previous = -999999;
        tween.time.scale = &g_AnimationTimeScale;
        tween.time.flags |= 1;
    }
    tween.time.fraction = 0.0f;
    tween.time.current = 0;
    tween.time.previous = -1;
}
