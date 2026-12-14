#pragma once
#include "StageTween.hpp"

// Independent operations on the existing fog tween layout.
void __stdcall SetStageFogTweenMode(StageFogTween *self, int mode);
void __stdcall SetStageFogTweenDuration(StageFogTween *self, int duration);
int __stdcall GetStageFogTweenDuration(const StageFogTween *self);
void __stdcall ClearStageFogTweenDuration(StageFogTween *self);
