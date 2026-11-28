#include "TextSurfaceRendering.hpp"
#include "TextSurfacePixels.hpp"

// Independent real inputs retain both complete rendering paths. This
// diagnostic address-anchor image is never executed.
extern "C" int __stdcall TextSurfaceRenderingProbe(int kind, int font,
    const char *text, int x, const RECT *destination, int height,
    COLORREF foreground, COLORREF shadow, IDirect3DTexture9 *texture,
    unsigned int spacing)
{
    if (kind == 1)
        RenderSolidTextSurface(font, destination, x, height, foreground, text, texture);
    else
        RenderOutlinedTextSurface(font, text, x, destination, height, foreground, shadow, texture, spacing);
    return 0;
}
