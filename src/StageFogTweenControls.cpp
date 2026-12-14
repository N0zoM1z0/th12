#include "StageFogTweenControls.hpp"

void __stdcall SetStageFogTweenMode(StageFogTween *self, int mode)
{
    self->mode = mode;
}
void __stdcall SetStageFogTweenDuration(StageFogTween *self, int duration)
{
    self->duration = duration;
}
int __stdcall GetStageFogTweenDuration(const StageFogTween *self)
{
    return self->duration;
}
void __stdcall ClearStageFogTweenDuration(StageFogTween *self)
{
    self->duration = 0;
}
