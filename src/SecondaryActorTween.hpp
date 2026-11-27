#pragma once
#include "AnimationTweenTypes.hpp"

// Distinct physical actor copies of the maintained animation pair operations.
// The shared 3Ch projection does not assert the original nominal class/TU.
AnimationFloatPair __stdcall StepSecondaryActorPairTween(AnimationFloatPairTween *self);
float __stdcall SecondaryActorPairTweenFactor(AnimationFloatPairTween *self);
