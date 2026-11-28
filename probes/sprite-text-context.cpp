#include "SpriteText.hpp"

// All actual service inputs remain independent. This diagnostic image's
// address anchors are never executed.
extern "C" void __stdcall SpriteTextProbe(int height, const char *text, int font,
    IDirect3DTexture9 *texture, const AnimationSpriteView *sprite, int x,
    COLORREF foreground, COLORREF shadow, int solid, unsigned int spacing)
{
    RenderSpriteText(height, text, font, texture, sprite, x, foreground, shadow, solid, spacing);
}
