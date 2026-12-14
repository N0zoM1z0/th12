#include "DirectInputSetup.hpp"
#include "ErrorLog.hpp"

__declspec(noinline) void InputDeviceOwnerView::ReleaseDirectInput8()
{
    if (directInput8)
    {
        directInput8->vtable->Release(directInput8);
        directInput8 = NULL;
    }
}

__declspec(noinline) int InitializeDirectInputDevices(InputDeviceOwnerView *owner)
{
    HINSTANCE instance = g_InputInstance;
    if ((owner->configurationFlags & 8) != 0)
        return -1;
    if (DirectInput8Create(instance, 0x800, g_DirectInputIID,
        reinterpret_cast<void **>(&owner->directInput8), NULL) < 0)
    {
        owner->directInput8 = NULL;
        AppendLog(&g_RuntimeLog.buffer, g_InputCreateFailureMessage);
        return -1;
    }
    DirectInput8View *input = owner->directInput8;
    if (input->vtable->CreateDevice(input, g_KeyboardGuid, &owner->keyboard, NULL) < 0)
    {
        if (owner->directInput8)
        {
            owner->directInput8->vtable->Release(owner->directInput8);
            owner->directInput8 = NULL;
        }
        AppendLog(&g_RuntimeLog.buffer, g_InputCreateFailureMessage);
        return -1;
    }
    if (InputSetupMethods(owner->keyboard)->SetDataFormat(owner->keyboard, g_KeyboardDataFormat) < 0)
    {
        DirectInputDeviceView *keyboard = owner->keyboard;
        if (keyboard)
        {
            InputSetupMethods(keyboard)->Release(keyboard);
            owner->keyboard = NULL;
        }
        if (owner->directInput8)
        {
            owner->directInput8->vtable->Release(owner->directInput8);
            owner->directInput8 = NULL;
        }
        AppendLog(&g_RuntimeLog.buffer, g_KeyboardFormatFailureMessage);
        return -1;
    }
    if (InputSetupMethods(owner->keyboard)->SetCooperativeLevel(owner->keyboard, g_InputWindow, 0x16) < 0)
    {
        DirectInputDeviceView *keyboard = owner->keyboard;
        if (keyboard)
        {
            InputSetupMethods(keyboard)->Release(keyboard);
            owner->keyboard = NULL;
        }
        owner->ReleaseDirectInput8();
        AppendLog(&g_RuntimeLog.buffer, g_KeyboardCoopFailureMessage);
        return -1;
    }
    DirectInputDeviceView *keyboard = owner->keyboard;
    InputSetupMethods(keyboard)->Acquire(keyboard);
    AppendLog(&g_RuntimeLog.buffer, g_KeyboardAcquireMessage);
    input = owner->directInput8;
    input->vtable->EnumDevices(input, 4, EnumerateJoystickDevice, NULL, 1);
    if (owner->joystick)
    {
        InputSetupMethods(owner->joystick)->SetDataFormat(owner->joystick, g_JoystickDataFormat);
        InputSetupMethods(owner->joystick)->SetCooperativeLevel(owner->joystick, g_InputWindow, 10);
        g_DirectInputCapabilities.size = sizeof(g_DirectInputCapabilities);
        InputSetupMethods(owner->joystick)->GetCapabilities(owner->joystick, &g_DirectInputCapabilities);
        DirectInputDeviceView *joystick = owner->joystick;
        g_EnumeratedJoystickIndex = 0;
        InputSetupMethods(joystick)->EnumObjects(joystick, EnumerateJoystickAxis, NULL, 0);
        AppendLog(&g_RuntimeLog.buffer, g_JoystickEnumeratedMessage);
    }
    return 0;
}

unsigned int InitializeInputDevices()
{
    g_InputRuntimeFlags &= ~0xc00u;
    InitializeDirectInputDevices(reinterpret_cast<InputDeviceOwnerView *>(&g_MainRuntime));
    unsigned int flags = g_InputRuntimeFlags;
    flags ^= (flags ^ ((g_KeyboardDevice != NULL) << 10)) & 0x400u;
    flags ^= (flags ^ ((g_JoystickDevice != NULL) << 11)) & 0x800u;
    g_InputRuntimeFlags = flags;
    return flags;
}

unsigned int InitializeInputDevicesAlternate()
{
    g_InputRuntimeFlags &= ~0xc00u;
    InitializeDirectInputDevices(reinterpret_cast<InputDeviceOwnerView *>(&g_MainRuntime));
    unsigned int flags = g_InputRuntimeFlags;
    flags ^= (flags ^ ((g_KeyboardDevice != NULL) << 10)) & 0x400u;
    flags ^= (flags ^ ((g_JoystickDevice != NULL) << 11)) & 0x800u;
    g_InputRuntimeFlags = flags;
    return flags;
}
