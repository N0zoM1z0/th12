#pragma once
#include "StageTween.hpp"

// Independent controls on the established four-vector tween layout.
// The original nominal method names and standalone callers remain unknown.
void __stdcall SetStageVectorTweenInitial(StageVectorTween *self, const CameraVector *value);
void __stdcall SetStageVectorTweenTarget(StageVectorTween *self, const CameraVector *value);
void __stdcall SetStageVectorTweenControl1(StageVectorTween *self, const CameraVector *value);
void __stdcall SetStageVectorTweenControl2(StageVectorTween *self, const CameraVector *value);
void __stdcall SetStageVectorTweenMode(StageVectorTween *self, int mode);
void __stdcall SetStageVectorTweenDuration(StageVectorTween *self, int duration);
int __stdcall GetStageVectorTweenDuration(const StageVectorTween *self);

typedef char StageVectorTweenControlsLayout[(offsetof(StageVectorTween, initial) == 0 &&
    offsetof(StageVectorTween, target) == 0xc &&
    offsetof(StageVectorTween, control1) == 0x18 &&
    offsetof(StageVectorTween, control2) == 0x24 &&
    offsetof(StageVectorTween, duration) == 0x44 &&
    offsetof(StageVectorTween, mode) == 0x48) ? 1 : -1];
