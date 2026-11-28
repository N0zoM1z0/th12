#pragma once
#include "TextSurface.hpp"

// Logical source inputs. The native outlined owner uses EAX font, ECX text,
// EDX x and six stack inputs; the solid owner uses EAX font plus six stack inputs.
// Actual callers determine those private assignments without a fabricated ABI.
void __stdcall RenderOutlinedTextSurface(int font, const char *text, int x,
    const RECT *destination, int height, COLORREF foreground, COLORREF shadow,
    IDirect3DTexture9 *texture, unsigned int spacing);
void __stdcall RenderSolidTextSurface(int font, const RECT *destination,
    int x, int height, COLORREF color, const char *text, IDirect3DTexture9 *texture);
