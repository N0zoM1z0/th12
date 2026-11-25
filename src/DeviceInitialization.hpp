#pragma once
#include "MainRuntime.hpp"
#include <d3d9.h>
#include <stddef.h>

struct DeviceInitializationView
{
    unsigned char unknown000[8];
    IDirect3DDevice9 *device;
    unsigned char unknown00c[0xdc - 0xc];
    D3DVIEWPORT9 viewport;
    D3DPRESENT_PARAMETERS presentation;
};
typedef char DeviceViewportOffset[(offsetof(DeviceInitializationView, viewport) == 0xdc) ? 1 : -1];
typedef char DevicePresentationOffset[(offsetof(DeviceInitializationView, presentation) == 0xf4) ? 1 : -1];
inline DeviceInitializationView &DeviceRuntime()
{
    return *reinterpret_cast<DeviceInitializationView *>(&g_MainRuntime);
}
void __cdecl ResetMainViewport();
void __cdecl PrimeDeviceBackBuffers();
