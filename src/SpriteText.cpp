#include "SpriteText.hpp"
#include "TextSurfaceRendering.hpp"

void __stdcall RenderSpriteText(int height, const char *text, int font,
    IDirect3DTexture9 *texture, const AnimationSpriteView *sprite, int x,
    COLORREF foreground, COLORREF shadow, int solid, unsigned int spacing)
{
    if (height <= 0) height = 17;
    else if (height <= 8) return;
    RECT destination;
    destination.left = static_cast<LONG>(sprite->left);
    destination.top = static_cast<LONG>(sprite->top);
    destination.right = static_cast<LONG>(sprite->right);
    destination.bottom = static_cast<LONG>(sprite->bottom);
    if (!solid)
        RenderOutlinedTextSurface(font, x, text, &destination, height,
            foreground, shadow, texture, spacing);
    else
        RenderSolidTextSurface(font, &destination, x, height, foreground, text, texture);
}
