#pragma once
#include "AnimationDocument.hpp"

// Real logical inputs; native EAX height / EBX text / EDI font assignment is
// recovered from callers, never imposed through a fabricated declaration.
void __stdcall RenderSpriteText(int height, const char *text, int font,
    IDirect3DTexture9 *texture, const AnimationSpriteView *sprite, int x,
    COLORREF foreground, COLORREF shadow, int solid, unsigned int spacing);
