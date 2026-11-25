#pragma once
#include "MainRuntime.hpp"
#include <d3d9.h>
#include <stddef.h>

struct RuntimeSurfaceOwnerView
{
    unsigned char unknown000[0x1ac];
    IDirect3DSurface9 *primarySurface, *secondarySurface, *backBuffer;
};
typedef char RuntimeSurfacePrimaryOffset[(offsetof(RuntimeSurfaceOwnerView, primarySurface) == 0x1ac) ? 1 : -1];
void __cdecl ReleaseRuntimeSurfaces();
