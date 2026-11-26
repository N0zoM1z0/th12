#include "MenuJoystick.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "JoystickButtons.hpp"

namespace
{
__forceinline void LoadBindings(MenuJoystickView *self)
{
    self->joystickBindings[0] = g_JoystickBindings.fire;
    self->joystickBindings[1] = g_JoystickBindings.bomb;
    self->joystickBindings[2] = g_JoystickBindings.slow;
    self->joystickBindings[3] = g_JoystickBindings.pause;
    self->joystickBindings[4] = g_JoystickBindings.skip;
}
}

int __stdcall UpdateMenuJoystickPage(MenuJoystickView *self)
{
    if (static_cast<unsigned int>(self->state) > 4) return 1;
    switch (self->state)
    {
    case 0:
        self->selection.position.count = 7;
        if (self->selection.position.count)
            self->selection.position.current = self->selection.position.count <= 0 ?
                self->selection.position.count - 1 : 0;
        else self->selection.position.current = 0;
        self->rootVmId = CreateSceneAnimationVmId(self->file, 2, 0x17, NULL, 0).value;
        SetConfigurationMenuState(self, 1);
        LoadBindings(self);
        ApplyMenuJoystickBindings(self);
        // Opening delay also runs on the initialization frame.
    case 1:
        if (self->time.current > 6)
        {
            SetConfigurationMenuState(self, 2);
            SignalAndExecuteAnimationEvent(AnimationVmId(self->rootVmId), 3);
            SignalSecondaryAnimationEvent(AnimationVmId(self->rootVmId),
                static_cast<short>(self->selection.position.current + 0x11));
            HighlightMenuJoystickSelection(self);
        }
        break;
    case 2:
    {
        MenuSelectionView *selection = &self->selection;
        selection->position.previous = selection->position.current;
        if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
            MoveMenuSelection(selection, -1);
        if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
            MoveMenuSelection(selection, 1);
        if (selection->position.previous != selection->position.current)
        {
            QueueMenuSound(10);
            SignalAndExecuteAnimationEvent(AnimationVmId(self->rootVmId), 3);
            SignalSecondaryAnimationEvent(AnimationVmId(self->rootVmId),
                static_cast<short>(selection->position.current + 7));
            HighlightMenuJoystickSelection(self);
        }
        unsigned char *buttons = PollJoystickButtons();
        for (int button = 0; button < 31; ++button)
            if (buttons[button] & 0x80)
            {
                if (selection->position.current <= 4)
                    AssignMenuJoystickButton(self, selection->position.current, button);
                break;
            }
        if ((g_InputState.pressed & 0x102) && selection->position.current == 6)
        {
            LoadBindings(self);
            ApplyMenuJoystickBindings(self);
            goto Back;
        }
        if (g_InputState.pressed & 0x80001)
        {
            if (selection->position.current == 5)
            {
                LoadBindings(self);
                ApplyMenuJoystickBindings(self);
                QueueMenuSound(7);
                return 1;
            }
            if (selection->position.current == 6)
            {
                g_JoystickBindings.fire = self->joystickBindings[0];
                g_JoystickBindings.bomb = self->joystickBindings[1];
                g_JoystickBindings.slow = self->joystickBindings[2];
                g_JoystickBindings.pause = self->joystickBindings[3];
                g_JoystickBindings.skip = self->joystickBindings[4];
                *reinterpret_cast<JoystickBindingsView *>(
                    reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x1cc) = g_JoystickBindings;
            Back:
                QueueMenuSound(9);
                SignalSecondaryAnimationEvent(AnimationVmId(self->rootVmId), 6);
                SetConfigurationMenuState(self, 4);
                return 1;
            }
        }
        break;
    }
    case 3: break;
    case 4:
        if (self->time.current >= 10)
        {
            SetConfigurationMenuPage(self, 3);
            PopMenuSelection(&self->selection);
        }
        break;
    }
    return 1;
}
