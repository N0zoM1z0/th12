#pragma once
#include "AnimationTweenTypes.hpp"

// Typed projection of the six reviewed VM tween destinations.
struct AnimationVmTweenSetupView
{
    unsigned char unknown000[0xe8];
    AnimationIntVectorTween color;
    AnimationIntScalarTween alpha;
    unsigned char unknown160[0x4c];
    AnimationFloatPairTween scale, secondaryScale;
    AnimationIntVectorTween secondaryColor;
    AnimationIntScalarTween secondaryAlpha;
};
typedef char AnimationVmTweenSetupLayout[
    (offsetof(AnimationVmTweenSetupView, color) == 0xe8 &&
     offsetof(AnimationVmTweenSetupView, alpha) == 0x134 &&
     offsetof(AnimationVmTweenSetupView, scale) == 0x1ac &&
     offsetof(AnimationVmTweenSetupView, secondaryScale) == 0x1e8 &&
     offsetof(AnimationVmTweenSetupView, secondaryColor) == 0x224 &&
     offsetof(AnimationVmTweenSetupView, secondaryAlpha) == 0x270) ? 1 : -1];

void __stdcall ConfigureAnimationScaleTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, const AnimationFloatPair *initial,
    const AnimationFloatPair *target);
void __stdcall ConfigureAnimationSecondaryScaleTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, const AnimationFloatPair *initial,
    const AnimationFloatPair *target);
void __stdcall ConfigureAnimationAlphaTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, unsigned char initial, unsigned char target);
void __stdcall ConfigureAnimationSecondaryAlphaTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, unsigned char initial, unsigned char target);
void __stdcall ConfigureAnimationColorTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, const unsigned char *initial,
    const unsigned char *target);
void __stdcall ConfigureAnimationSecondaryColorTween(AnimationVmTweenSetupView *self,
    int duration, unsigned char mode, const unsigned char *initial,
    const unsigned char *target);
