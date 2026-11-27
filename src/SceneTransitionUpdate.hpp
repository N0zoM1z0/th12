#pragma once
#include "SceneTransition.hpp"

int __fastcall UpdateSceneTransitionDecreasingAlphaCallback(void *context);
int __fastcall UpdateSceneTransitionIncreasingAlphaCallback(void *context);
int __fastcall UpdateSceneTransitionPulseCallback(void *context);
int __fastcall UpdateSceneTransitionRepeatingAlphaCallback(void *context);
int __fastcall UpdateSceneTransitionLinearShakeCallback(void *context);
int __fastcall UpdateSceneTransitionEnvelopeShakeCallback(void *context);
