#include "AnimationVmTweenSetup.hpp"

namespace
{
__forceinline void InitializeTweenTime(StageTimerView &time)
{
    if (!(time.flags & 1))
    {
        time.fraction = 0.0f;
        time.current = 0;
        time.previous = -999999;
        time.scale = &g_AnimationTimeScale;
        time.flags |= 1;
    }
}
__forceinline void ResetTweenTime(StageTimerView &time)
{
    InitializeTweenTime(time);
    time.current = 0;
    time.previous = -1;
    time.fraction = 0.0f;
}
__forceinline AnimationIntVector ColorVector(const unsigned char *bytes)
{
    AnimationIntVector result = {bytes[0], bytes[1], bytes[2]};
    return result;
}
}

void __stdcall ConfigureAnimationScaleTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, const AnimationFloatPair *initial,
    const AnimationFloatPair *target)
{
    self->scale.duration = duration;
    self->scale.mode = mode;
    self->scale.initial = *initial;
    self->scale.target = *target;
    ResetTweenTime(self->scale.time);
}

void __stdcall ConfigureAnimationSecondaryScaleTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, const AnimationFloatPair *initial,
    const AnimationFloatPair *target)
{
    self->secondaryScale.duration = duration;
    self->secondaryScale.mode = mode;
    self->secondaryScale.initial = *initial;
    self->secondaryScale.target = *target;
    ResetTweenTime(self->secondaryScale.time);
}

#pragma optimize("s", on)
void __stdcall ConfigureAnimationAlphaTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, unsigned char initial, unsigned char target)
{
    self->alpha.duration = duration;
    self->alpha.mode = mode;
    self->alpha.initial = initial;
    self->alpha.control1 = 0;
    self->alpha.control2 = 0;
    self->alpha.target = target;
    StageTimerView &time = self->alpha.time;
    InitializeTweenTime(time);
    time.fraction = 0.0f;
    time.current = 0;
    // Publish the previous frame with a store, not a read-modify-write.
    static_cast<volatile int &>(time.previous) = -1;
}
#pragma optimize("", on)

void __stdcall ConfigureAnimationSecondaryAlphaTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, unsigned char initial, unsigned char target)
{
    self->secondaryAlpha.duration = duration;
    self->secondaryAlpha.mode = mode;
    self->secondaryAlpha.initial = initial;
    self->secondaryAlpha.target = target;
    ResetTweenTime(self->secondaryAlpha.time);
}

void __stdcall ConfigureAnimationColorTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, const unsigned char *initial,
    const unsigned char *target)
{
    self->color.duration = duration;
    AnimationIntVector zero = {0, 0, 0};
    self->color.control1 = zero;
    self->color.control2 = zero;
    self->color.mode = mode;
    AnimationIntVector initialValue = ColorVector(initial);
    AnimationIntVector targetValue = ColorVector(target);
    self->color.initial = initialValue;
    self->color.target = targetValue;
    ResetTweenTime(self->color.time);
}

void __stdcall ConfigureAnimationSecondaryColorTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, const unsigned char *initial,
    const unsigned char *target)
{
    self->secondaryColor.duration = duration;
    AnimationIntVector zero = {0, 0, 0};
    self->secondaryColor.control1 = zero;
    self->secondaryColor.control2 = zero;
    self->secondaryColor.mode = mode;
    AnimationIntVector initialValue = ColorVector(initial);
    AnimationIntVector targetValue = ColorVector(target);
    self->secondaryColor.initial = initialValue;
    self->secondaryColor.target = targetValue;
    ResetTweenTime(self->secondaryColor.time);
}
