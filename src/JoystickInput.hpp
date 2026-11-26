#pragma once
#include "InputBackend.hpp"
#include "MainRuntime.hpp"
#include <MMSystem.h>
#include <stddef.h>

struct JoystickBindingsView
{
    short fire, bomb, slow, pause;
    short unknown008[4];
    short skip;
};
// Thresholds are fields of the existing runtime root, not new globals.
struct JoystickConfigurationView
{
    unsigned char unknown000[0x1de];
    short thresholdX, thresholdY;
};
struct __declspec(align(8)) JoystickState2View
{
    LONG x, y, z, rx, ry, rz;
    LONG sliders[2];
    DWORD pov[4];
    BYTE buttons[128];
    BYTE unknown0b0[0x60];
};
struct InputBindingDefaultsView
{
    unsigned char unknown000[0x134];
    JoystickBindingsView bindings;
    InputBindingDefaultsView *InitializeInputBindingDefaults();
};
typedef char JoystickBindingSize[(sizeof(JoystickBindingsView) == 18) ? 1 : -1];
typedef char JoystickSkipOffset[(offsetof(JoystickBindingsView, skip) == 16) ? 1 : -1];
typedef char JoystickThresholdOffset[(offsetof(JoystickConfigurationView, thresholdX) == 0x1de) ? 1 : -1];
typedef char JoystickStateSize[(sizeof(JoystickState2View) == 0x110) ? 1 : -1];
typedef char JoystickButtonsOffset[(offsetof(JoystickState2View, buttons) == 0x30) ? 1 : -1];
typedef char JoystickCapsXOffset[(offsetof(JOYCAPSA, wXmin) == 0x24) ? 1 : -1];
typedef char JoystickCapsSize[(sizeof(JOYCAPSA) == 0x194) ? 1 : -1];
typedef char InputBindingsOffset[(offsetof(InputBindingDefaultsView, bindings) == 0x134) ? 1 : -1];

extern JOYCAPSA g_JoystickCapabilities;
extern JoystickBindingsView g_JoystickBindings;
extern DirectInputDeviceView *g_JoystickDevice;
extern const char g_InputAcquireMessage[];
extern const char g_JoystickUnavailableMessage[];
void __cdecl InputAcquireHook(const char *format, ...);
int __cdecl InitializeWinmmJoystickCapabilities();
