#include "SoundTestMenu.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
__forceinline void SelectFirst(MenuSelectionView &selection)
{
    int count = selection.position.count;
    if (count == 0) selection.position.current = 0;
    else if (count > 0) selection.position.current = 0;
    else selection.position.current = count - 1;
}
}

int __stdcall UpdateSoundTestMenu(SoundTestMenuView *self)
{
    const volatile InputStateView &input = g_InputState;
    switch (self->state)
    {
    case 0:
        SelectFirst(self->choices);
        self->choices.position.count = 2;
        self->choices.wrapEnabled = 1;
        SelectFirst(self->sounds);
        self->sounds.position.count = 60;
        self->sounds.wrapEnabled = 1;
        self->state = 1;
    case 1:
        self->choices.position.previous = self->choices.position.current;
        if ((input.pressed & 0x20) || (input.repeat & 0x20))
            MoveMenuSelection(&self->choices, 1);
        if ((input.pressed & 0x10) || (input.repeat & 0x10))
            MoveMenuSelection(&self->choices, -1);
        switch (self->choices.position.current)
        {
        case 1:
            if (input.pressed & 0x80001)
            {
                SessionMainRuntimePrefixView *runtime =
                    reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime);
                runtime->mode = ((~(g_MainRuntime.flags >> 13)) & 1) | 2;
            }
            break;
        case 0:
            self->sounds.position.previous = self->sounds.position.current;
            if ((input.pressed & 0x80) || (input.repeat & 0x80))
                MoveMenuSelection(&self->sounds, 1);
            if ((input.pressed & 0x40) || (input.repeat & 0x40))
                MoveMenuSelection(&self->sounds, -1);
            if (input.pressed & 0x80001)
                QueueMenuSound(0, self->sounds.position.current);
            if (input.pressed & 0x102)
                RequestSoundEffectStop(self->sounds.position.current);
            break;
        }
        break;
    }
    return 1;
}
