#pragma once
#include "InputBackend.hpp"
#include "MainRuntime.hpp"
#include <stddef.h>

struct DirectInput8View;
struct DirectInputObjectView
{
    unsigned char unknown000[0x18];
    DWORD type;
};
struct DirectInputAxisRangeView
{
    DWORD size, headerSize, object, how;
    LONG minimum, maximum;
};
struct DirectInputCapabilitiesView
{
    DWORD size;
    unsigned char unknown004[0x28];
};
struct DirectInput8Methods
{
    void *queryInterface, *addRef;
    ULONG (__stdcall *Release)(DirectInput8View *);
    HRESULT (__stdcall *CreateDevice)(DirectInput8View *, const void *, DirectInputDeviceView **, void *);
    HRESULT (__stdcall *EnumDevices)(DirectInput8View *, DWORD,
        BOOL (__stdcall *)(const unsigned char *, void *), void *, DWORD);
};
struct DirectInput8View { DirectInput8Methods *vtable; };
struct DirectInputSetupMethods
{
    void *queryInterface, *addRef;
    ULONG (__stdcall *Release)(DirectInputDeviceView *);
    HRESULT (__stdcall *GetCapabilities)(DirectInputDeviceView *, DirectInputCapabilitiesView *);
    HRESULT (__stdcall *EnumObjects)(DirectInputDeviceView *,
        BOOL (__stdcall *)(const DirectInputObjectView *, void *), void *, DWORD);
    void *getProperty;
    HRESULT (__stdcall *SetProperty)(DirectInputDeviceView *, const void *, const DirectInputAxisRangeView *);
    HRESULT (__stdcall *Acquire)(DirectInputDeviceView *);
    void *unacquire, *getDeviceState, *getDeviceData;
    HRESULT (__stdcall *SetDataFormat)(DirectInputDeviceView *, const void *);
    void *setEventNotification;
    HRESULT (__stdcall *SetCooperativeLevel)(DirectInputDeviceView *, HWND, DWORD);
};
inline DirectInputSetupMethods *InputSetupMethods(DirectInputDeviceView *device)
{
    return reinterpret_cast<DirectInputSetupMethods *>(device->vtable);
}

// Partial projection of the existing MainRuntime root, not a new allocation.
struct InputDeviceOwnerView
{
    unsigned char unknown000[0x0c];
    DirectInput8View *directInput8;
    unsigned char unknown010[0x10];
    DirectInputDeviceView *keyboard, *joystick;
    unsigned char unknown028[0x1d8];
    DWORD configurationFlags;
    void ReleaseDirectInput8();
};
typedef char InputDeviceOwnerOffsets[(offsetof(InputDeviceOwnerView, keyboard) == 0x20 &&
    offsetof(InputDeviceOwnerView, joystick) == 0x24 &&
    offsetof(InputDeviceOwnerView, configurationFlags) == 0x200) ? 1 : -1];
typedef char InputRangeLayout[(sizeof(DirectInputAxisRangeView) == 0x18 &&
    offsetof(DirectInputObjectView, type) == 0x18 &&
    sizeof(DirectInputCapabilitiesView) == 0x2c) ? 1 : -1];

extern DirectInput8View *g_DirectInput8;
extern DirectInputDeviceView *g_JoystickDevice;
extern int g_EnumeratedJoystickIndex;
extern DirectInputCapabilitiesView g_DirectInputCapabilities;
extern HWND g_InputWindow;
extern HINSTANCE g_InputInstance;
extern const unsigned char g_DirectInputIID[], g_KeyboardGuid[];
extern const unsigned char g_KeyboardDataFormat[], g_JoystickDataFormat[];
extern const char g_InputCreateFailureMessage[], g_KeyboardFormatFailureMessage[];
extern const char g_KeyboardCoopFailureMessage[], g_KeyboardAcquireMessage[];
extern const char g_JoystickEnumeratedMessage[];
extern "C" HRESULT __stdcall DirectInput8Create(HINSTANCE, DWORD, const void *, void **, void *);
BOOL __stdcall EnumerateJoystickDevice(const unsigned char *, void *);
BOOL __stdcall EnumerateJoystickAxis(const DirectInputObjectView *, void *);
int InitializeDirectInputDevices(InputDeviceOwnerView *);
unsigned int InitializeInputDevices();
// Separate native duplicate at 00451C20; its entry reference remains unknown.
unsigned int InitializeInputDevicesAlternate();
