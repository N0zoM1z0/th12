#include "MenuAnimation.hpp"

namespace
{
__forceinline void Event(MenuJoystickView *self, int script, short event)
{
    MenuAnimationVmView *vm = FindMenuAnimationChild(self, g_RenderBatch, script);
    AnimationEventVmView *state = reinterpret_cast<AnimationEventVmView *>(vm);
    if (state->callback) state->callback(state, event);
    state->event = event;
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
}
__forceinline void Digits(MenuJoystickView *self, int row, short event)
{
    Event(self, row * 2 + 0x3b, event);
    Event(self, row * 2 + 0x3c, event);
    Event(self, row * 2 + 0x45, event);
    Event(self, row * 2 + 0x46, event);
}
}

void __stdcall HighlightMenuJoystickSelection(MenuJoystickView *self)
{
    int row = 0;
    for (; row < self->selection.position.current; ++row)
    {
        Event(self, row + 0x2d, 0x1e);
        Event(self, row + 0x34, 0x1e);
        if (row <= 4) Digits(self, row, 0x1e);
    }
    // Native resumes from the first loop's actual terminal row, not a new
    // snapshot of current. VM callbacks may have changed that selection.
    for (++row; row < 7; ++row)
    {
        Event(self, row + 0x2d, 0x1f);
        Event(self, row + 0x34, 0x1f);
    }
    for (row = self->selection.position.current + 1; row < 5; ++row)
        Digits(self, row, 0x1f);
}
