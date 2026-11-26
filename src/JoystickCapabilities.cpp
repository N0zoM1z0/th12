#include "JoystickInput.hpp"
#include "ErrorLog.hpp"

int __cdecl InitializeWinmmJoystickCapabilities()
{
    JOYINFOEX info;
    info.dwSize = sizeof(info);
    info.dwFlags = 0xff;
    if (joyGetPosEx(0, &info) != 0 && joyGetPosEx(1, &info) != 0)
    {
        AppendLog(&g_RuntimeLog.buffer, g_JoystickUnavailableMessage);
        return 1;
    }
    // Native always queries device zero, even after the slot-one fallback.
    joyGetDevCapsA(0, &g_JoystickCapabilities, sizeof(g_JoystickCapabilities));
    return 0;
}
