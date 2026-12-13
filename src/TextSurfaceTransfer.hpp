#pragma once
#include "TextSurface.hpp"

// Separate native surface transfers. The receiver is not necessarily the
// global text workspace.
bool __stdcall ReadTextSurface(TextSurfaceView *self, IDirect3DSurface9 *surface);
bool __stdcall WriteTextSurface(TextSurfaceView *self, IDirect3DSurface9 *surface);
bool __stdcall BlendTextSurface(TextSurfaceView *self, int y, IDirect3DSurface9 *surface,
    int x, int width, int height);
