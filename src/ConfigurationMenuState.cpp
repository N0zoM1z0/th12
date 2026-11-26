#include "MenuJoystick.hpp"

namespace
{
__forceinline void ResetMenuTimer(StageTimerView *time)
{
    if (!(time->flags & 1))
    {
        time->fraction = 0.0f;
        time->current = 0;
        time->previous = -999999;
        time->scale = &g_AnimationTimeScale;
        time->flags |= 1;
    }
    time->current = 0;
    time->fraction = 0.0f;
    time->previous = -1;
}
}
void __stdcall SetConfigurationMenuPage(MenuJoystickView *self, int page)
{
    self->previousPage = self->page;
    self->page = page;
    self->state = 0;
    ResetMenuTimer(&self->time);
}
void __stdcall SetConfigurationMenuState(MenuJoystickView *self, int state)
{
    self->state = state;
    ResetMenuTimer(&self->time);
}
