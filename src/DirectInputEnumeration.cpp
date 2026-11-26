#include "DirectInputSetup.hpp"

BOOL __stdcall EnumerateJoystickDevice(const unsigned char *description, void *context)
{
    (void)context;
    DirectInputDeviceView **devices = &g_JoystickDevice;
    for (int index = 0; index < 1; ++index)
    {
        if (devices[index] == NULL)
        {
            DirectInput8View *input = g_DirectInput8;
            input->vtable->CreateDevice(input, description + 4, &devices[index], NULL);
            // Native continues after either success or failure. A following
            // callback stops enumeration once the single slot is populated.
            return TRUE;
        }
    }
    return FALSE;
}

BOOL __stdcall EnumerateJoystickAxis(const DirectInputObjectView *object, void *context)
{
    (void)context;
    DWORD type = object->type;
    DirectInputAxisRangeView range;
    if ((type & 3) != 0)
    {
        range.size = sizeof(range);
        range.headerSize = 16;
        range.object = type;
        range.how = 2;
        range.minimum = -1000;
        range.maximum = 1000;
        DirectInputDeviceView *device = (&g_JoystickDevice)[g_EnumeratedJoystickIndex];
        DirectInputSetupMethods *vtable =
            reinterpret_cast<DirectInputSetupMethods *>(device->vtable);
        if (vtable->SetProperty(device, reinterpret_cast<const void *>(4), &range) < 0)
            return FALSE;
    }
    return TRUE;
}
