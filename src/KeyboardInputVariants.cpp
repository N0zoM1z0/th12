#include "KeyboardInputVariants.hpp"
#include "KeyboardButtonMapping.hpp"

unsigned int __stdcall PollIndexedKeyboardInput(int index)
{
    BYTE keys[256];
    unsigned int buttons = 0;
    unsigned char *base = reinterpret_cast<unsigned char *>(&g_InputState);
    InputStateView *state = reinterpret_cast<InputStateView *>(base + index * sizeof(IndexedInputStateSlotView));
    if (g_KeyboardPollingEnabled)
    {
        if ((g_InputRuntimeFlags & 0x400) == 0)
        {
            GetKeyboardState(keys);
            buttons = VirtualKeyButtons<false>(keys);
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
                buttons = ScanCodeButtons<false>(keys);
        }
    }
    buttons = MergeJoystickInput(buttons);
    state->previous = state->current;
    state->current = buttons;
    UpdateInputRepeatState(state);
    return buttons;
}

unsigned int __cdecl ReadCombinedInputButtons()
{
    BYTE keys[256];
    unsigned int buttons = 0;
    if (g_KeyboardPollingEnabled)
    {
        if ((g_InputRuntimeFlags & 0x400) == 0)
        {
            GetKeyboardState(keys);
            buttons = VirtualKeyButtons<false>(keys);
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
                buttons = ScanCodeButtons<false>(keys);
        }
    }
    buttons = MergeJoystickInput(buttons);
    return buttons;
}
