#include "TextSurfaceTransfer.hpp"

extern "C" bool __stdcall TextSurfaceTransferProbe(TextSurfaceView *self,
    IDirect3DSurface9 *surface, int x, int y, int width, int height, int operation)
{
    switch (operation)
    {
    case 0: return ReadTextSurface(self, surface);
    case 1: return WriteTextSurface(self, surface);
    default: return BlendTextSurface(self, y, surface, x, width, height);
    }
}
