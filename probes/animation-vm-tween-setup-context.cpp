#include "AnimationVmTweenSetup.hpp"

// Independent operands keep all six complete owners in this diagnostic image.
extern "C" void __stdcall AnimationVmTweenSetupProbe(int operation,
    AnimationVmTweenSetupView *vm, int duration, unsigned char mode,
    const AnimationFloatPair *initialPair, const AnimationFloatPair *targetPair,
    const unsigned char *initialColor, const unsigned char *targetColor,
    unsigned char initialAlpha, unsigned char targetAlpha)
{
    switch (operation)
    {
    case 0: ConfigureAnimationScaleTween(vm, duration, mode, initialPair, targetPair); break;
    case 1: ConfigureAnimationSecondaryScaleTween(vm, duration, mode, initialPair, targetPair); break;
    case 2: ConfigureAnimationAlphaTween(vm, duration, mode, initialAlpha, targetAlpha); break;
    case 3: ConfigureAnimationSecondaryAlphaTween(vm, duration, mode, initialAlpha, targetAlpha); break;
    case 4: ConfigureAnimationColorTween(vm, duration, mode, initialColor, targetColor); break;
    case 5: ConfigureAnimationSecondaryColorTween(vm, duration, mode, initialColor, targetColor); break;
    }
}
