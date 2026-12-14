#include "StageVectorTweenControls.hpp"

void __stdcall SetStageVectorTweenInitial(StageVectorTween *self, const CameraVector *value)
{
    self->initial = *value;
}

void __stdcall SetStageVectorTweenTarget(StageVectorTween *self, const CameraVector *value)
{
    self->target = *value;
}

void __stdcall SetStageVectorTweenControl1(StageVectorTween *self, const CameraVector *value)
{
    self->control1 = *value;
}

void __stdcall SetStageVectorTweenControl2(StageVectorTween *self, const CameraVector *value)
{
    self->control2 = *value;
}

void __stdcall SetStageVectorTweenMode(StageVectorTween *self, int mode)
{
    self->mode = mode;
}

void __stdcall SetStageVectorTweenDuration(StageVectorTween *self, int duration)
{
    self->duration = duration;
}

int __stdcall GetStageVectorTweenDuration(const StageVectorTween *self)
{
    return self->duration;
}
