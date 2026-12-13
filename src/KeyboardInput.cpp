#include "KeyboardButtonMapping.hpp"

// TH12 0x00462EC0..0x00463237. Keyboard state is followed by joystick merge,
// publication of previous/current bits, then the shared repeat/edge update.
unsigned int PollKeyboardInput()
{
    BYTE keys[256];
    unsigned int buttons = 0;
    if (g_KeyboardPollingEnabled)
    {
        if ((g_InputRuntimeFlags & 0x400) == 0)
        {
            GetKeyboardState(keys);
            buttons = VirtualKeyButtons<true>(keys);
        }
        else
        {
            HRESULT result = g_KeyboardDevice->vtable->GetDeviceState(g_KeyboardDevice, 256, keys);
            buttons = 0;
            if (result == static_cast<HRESULT>(0x8007001e))
                g_KeyboardDevice->vtable->Acquire(g_KeyboardDevice);
            else if (result != 0)
                g_KeyboardDevice->vtable->Acquire(g_KeyboardDevice);
            else
                buttons = ScanCodeButtons<true>(keys);
        }
    }
    buttons = MergeJoystickInput(buttons);
    g_InputState.previous = g_InputState.current;
    g_InputState.current = buttons;
    UpdateInputRepeatState(&g_InputState);
    return buttons;
}
