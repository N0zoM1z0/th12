#include "TextSurfaceRendering.hpp"
#include "TextSurfacePixels.hpp"
#include "AnimationTexture.hpp"
#include <string.h>

namespace
{
__forceinline HFONT TextSurfaceFont(int font)
{
    if (font == 0) return g_LargeGothicFont;
    if (font == 1) return g_LargeMinchoFont;
    if (font == 2) return g_SmallGothicFont;
    return g_SmallMinchoFont;
}
__forceinline void UploadTextSurface(IDirect3DTexture9 *texture,
    const RECT *destination, int height)
{
    RECT source = {0, 0, (destination->right - destination->left) * 2 + 22, height * 2 + 2};
    if (source.right > 1024) source.right = 1024;
    IDirect3DSurface9 *surface;
    texture->GetSurfaceLevel(0, &surface);
    D3DXLoadSurfaceFromMemory(surface, NULL, destination, g_TextSurface.pixels,
        g_TextSurface.format, g_TextSurface.pitch, NULL, &source, 4, 0);
    if (surface) surface->Release();
}
}

void __stdcall RenderOutlinedTextSurface(int font, const char *text, int x,
    const RECT *destination, int height, COLORREF foreground, COLORREF shadow,
    IDirect3DTexture9 *texture, unsigned int spacing)
{
    HFONT selected = TextSurfaceFont(font);
    if (height < 17) height = 17;
    memset(g_TextSurface.pixels, 0, g_TextSurface.imageBytes);
    HDC dc = g_TextSurface.dc;
    HGDIOBJ previous = SelectObject(dc, selected);
    InvertTextSurfaceAlpha(height * 2 + 6);
    SetBkMode(dc, TRANSPARENT);
    int length = static_cast<int>(strlen(text));
    if (!spacing)
    {
        SetTextColor(dc, shadow);
        x *= 2;
        TextOutA(dc, x + 2, 4, text, length);
        TextOutA(dc, x - 2, 4, text, length);
        TextOutA(dc, x + 2, 0, text, length);
        TextOutA(dc, x - 2, 0, text, length);
        SetTextColor(dc, foreground);
        TextOutA(dc, x, 2, text, length);
    }
    else
    {
        char pair[3] = {0, 0, 0};
        x = x * 2 - 2;
        for (int at = 0; at < length; at += 2)
        {
            SetTextColor(dc, shadow);
            pair[0] = text[at]; pair[1] = text[at + 1];
            TextOutA(dc, x + 4, 4, pair, 2);
            TextOutA(dc, x, 4, pair, 2);
            TextOutA(dc, x + 4, 0, pair, 2);
            TextOutA(dc, x, 0, pair, 2);
            SetTextColor(dc, foreground);
            TextOutA(dc, x + 2, 2, pair, 2);
            x += spacing * 2;
        }
    }
    SelectObject(dc, previous);
    InvertTextSurfaceAlpha(height * 2 + 6);
    FillTextSurfaceTransparentColors(height * 2 + 6);
    SelectObject(dc, previous);
    UploadTextSurface(texture, destination, height);
}

void __stdcall RenderSolidTextSurface(int font, const RECT *destination,
    int x, int height, COLORREF color, const char *text, IDirect3DTexture9 *texture)
{
    HFONT selected = TextSurfaceFont(font);
    if (height < 17) height = 17;
    unsigned short packed = static_cast<unsigned short>(
        (((color >> 20) & 0xf) << 8) | (((color >> 12) & 0xf) << 4) | ((color >> 4) & 0xf));
    unsigned short *pixels = static_cast<unsigned short *>(g_TextSurface.pixels);
    for (int offset = 0; offset < static_cast<int>(g_TextSurface.imageBytes); offset += 2)
        *pixels++ = packed;
    HDC dc = g_TextSurface.dc;
    HGDIOBJ previous = SelectObject(dc, selected);
    int rows = height * 2 + 6;
    InvertTextSurfaceAlpha(rows);
    SetBkMode(dc, TRANSPARENT);
    int length = static_cast<int>(strlen(text));
    SetTextColor(dc, color);
    TextOutA(dc, x * 2, 0, text, length);
    SelectObject(dc, previous);
    InvertTextSurfaceAlpha(rows);
    FillTextSurfaceTransparentColors(rows);
    SelectObject(dc, previous);
    UploadTextSurface(texture, destination, height);
}
