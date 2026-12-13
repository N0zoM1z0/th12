#include "AnimationVmTweenSetup.hpp"
#include <assert.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;

namespace
{
void CheckTimer(const StageTimerView &timer, float *scale, unsigned int flags)
{
    assert(timer.previous == -1 && timer.current == 0 && timer.fraction == 0.0f);
    assert(timer.scale == scale && timer.flags == flags);
}
typedef void (__stdcall *PairSetup)(AnimationVmTweenSetupView *, int, unsigned char,
    const AnimationFloatPair *, const AnimationFloatPair *);
typedef void (__stdcall *ScalarSetup)(AnimationVmTweenSetupView *, int, unsigned char,
    unsigned char, unsigned char);
typedef void (__stdcall *ColorSetup)(AnimationVmTweenSetupView *, int, unsigned char,
    const unsigned char *, const unsigned char *);

void CheckPair(PairSetup configure, AnimationFloatPairTween AnimationVmTweenSetupView::*member)
{
    AnimationVmTweenSetupView vm;
    memset(&vm, 0, sizeof(vm));
    AnimationFloatPairTween &tween = vm.*member;
    tween.control1 = AnimationFloatPair(13.0f, 17.0f);
    tween.control2 = AnimationFloatPair(19.0f, 23.0f);
    // Pair owners copy the words, including NaN payloads and negative zero.
    const unsigned int initialBits[] = {0x7fc12345u, 0x80000000u};
    AnimationFloatPair initial, target(2.5f, -3.0f);
    memcpy(&initial, initialBits, sizeof(initial));
    configure(&vm, -7, 255, &initial, &target);
    assert(memcmp(&tween.initial, initialBits, sizeof(initial)) == 0);
    assert(tween.target.x == 2.5f && tween.target.y == -3.0f);
    assert(tween.control1.x == 13.0f && tween.control1.y == 17.0f);
    assert(tween.control2.x == 19.0f && tween.control2.y == 23.0f);
    assert(tween.duration == -7 && tween.mode == 255);
    CheckTimer(tween.time, &g_AnimationTimeScale, 1);
    float alternateScale = 0.5f;
    tween.time.scale = &alternateScale;
    tween.time.flags = 0x81;
    configure(&vm, 0, 0, &initial, &target);
    CheckTimer(tween.time, &alternateScale, 0x81);
}
void CheckScalar(ScalarSetup configure,
    AnimationIntScalarTween AnimationVmTweenSetupView::*member, bool clearsControls)
{
    AnimationVmTweenSetupView vm;
    memset(&vm, 0, sizeof(vm));
    AnimationIntScalarTween &tween = vm.*member;
    tween.control1 = 17;
    tween.control2 = 19;
    configure(&vm, 9, 254, 255, 128);
    assert(tween.initial == 255 && tween.target == 128);
    assert(tween.duration == 9 && tween.mode == 254);
    assert(tween.control1 == (clearsControls ? 0 : 17));
    assert(tween.control2 == (clearsControls ? 0 : 19));
    CheckTimer(tween.time, &g_AnimationTimeScale, 1);
    float alternateScale = 2.0f;
    tween.time.scale = &alternateScale;
    tween.time.flags = 0x41;
    tween.time.previous = 23;
    tween.time.current = 24;
    tween.time.fraction = 24.25f;
    configure(&vm, -1, 255, 0, 1);
    assert(tween.duration == -1 && tween.mode == 255);
    assert(tween.initial == 0 && tween.target == 1);
    CheckTimer(tween.time, &alternateScale, 0x41);
}
void CheckColor(ColorSetup configure,
    AnimationIntVectorTween AnimationVmTweenSetupView::*member)
{
    AnimationVmTweenSetupView vm;
    memset(&vm, 0, sizeof(vm));
    AnimationIntVectorTween &tween = vm.*member;
    const unsigned char initial[] = {255, 128, 1}, target[] = {3, 254, 170};
    configure(&vm, 5, 255, initial, target);
    assert(tween.initial.x == 255 && tween.initial.y == 128 && tween.initial.z == 1);
    assert(tween.target.x == 3 && tween.target.y == 254 && tween.target.z == 170);
    assert(tween.control1.x == 0 && tween.control1.y == 0 && tween.control1.z == 0);
    assert(tween.control2.x == 0 && tween.control2.y == 0 && tween.control2.z == 0);
    assert(tween.duration == 5 && tween.mode == 255);
    CheckTimer(tween.time, &g_AnimationTimeScale, 1);

    // Both inputs can alias the destination: capture all six bytes before stores.
    tween.initial.x = 0x00332211;
    tween.target.x = 0x00665544;
    float alternateScale = 2.0f;
    tween.time.scale = &alternateScale;
    tween.time.flags = 0x81;
    configure(&vm, 0, 0, reinterpret_cast<unsigned char *>(&tween.target),
        reinterpret_cast<unsigned char *>(&tween.initial));
    assert(tween.initial.x == 0x44 && tween.initial.y == 0x55 && tween.initial.z == 0x66);
    assert(tween.target.x == 0x11 && tween.target.y == 0x22 && tween.target.z == 0x33);
    CheckTimer(tween.time, &alternateScale, 0x81);

    // Native control clearing precedes byte input capture.
    tween.control1.x = 0x00332211;
    configure(&vm, 0, 0, reinterpret_cast<unsigned char *>(&tween.control1), target);
    assert(tween.initial.x == 0 && tween.initial.y == 0 && tween.initial.z == 0);
}
}

int main()
{
    CheckPair(ConfigureAnimationScaleTween, &AnimationVmTweenSetupView::scale);
    CheckPair(ConfigureAnimationSecondaryScaleTween, &AnimationVmTweenSetupView::secondaryScale);
    CheckScalar(ConfigureAnimationAlphaTween, &AnimationVmTweenSetupView::alpha, true);
    CheckScalar(ConfigureAnimationSecondaryAlphaTween, &AnimationVmTweenSetupView::secondaryAlpha, false);
    CheckColor(ConfigureAnimationColorTween, &AnimationVmTweenSetupView::color);
    CheckColor(ConfigureAnimationSecondaryColorTween, &AnimationVmTweenSetupView::secondaryColor);
    return 0;
}
