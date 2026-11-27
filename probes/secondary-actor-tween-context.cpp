#include "SecondaryActorTween.hpp"

// Actual state-to-pair-return contract, without another direct factor root.
// This address-anchor diagnostic image is never executed.
extern "C" void __stdcall SecondaryActorTweenProbe(AnimationFloatPairTween *self,
    AnimationFloatPair *result)
{
    *result = StepSecondaryActorPairTween(self);
}
