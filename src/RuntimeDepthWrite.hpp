#pragma once
#include "MainRuntime.hpp"
#include <d3d9.h>

// Observed cache cell adjacent to the fog-enabled state, not a complete
// runtime allocation claim.
struct RuntimeDepthWriteView
{
    unsigned char unknown000[0x994];
    int depthWriteEnabled;
};
typedef char RuntimeDepthWriteOffset[
    offsetof(RuntimeDepthWriteView, depthWriteEnabled) == 0x994 ? 1 : -1];

HRESULT __stdcall EnableRuntimeDepthWrite(MainRuntimeView *self);
HRESULT __stdcall DisableRuntimeDepthWrite(MainRuntimeView *self);
HRESULT __stdcall FlushAndSetRuntimeRenderState(MainRuntimeView *self,
    D3DRENDERSTATETYPE state, DWORD value);
