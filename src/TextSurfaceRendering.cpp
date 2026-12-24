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
// The upload rectangle is constructed in place; a brace initialiser loses the
// two extra stack slots both renderers reserve.
struct TextUploadRect : RECT
{
    __forceinline TextUploadRect(int columns, int rows)
    {
        left = 0;
        top = 0;
        right = columns;
        bottom = rows;
    }
};
__forceinline void UploadTextSurface(IDirect3DTexture9 *texture,
    const RECT *destination, int height)
{
    TextUploadRect source((destination->right - destination->left) * 2 + 22, height * 2 + 2);
    if (source.right > 1024) source.right = 1024;
    IDirect3DSurface9 *surface;
    texture->GetSurfaceLevel(0, &surface);
    D3DXLoadSurfaceFromMemory(surface, NULL, destination, g_TextSurface.pixels,
        g_TextSurface.format, g_TextSurface.pitch, NULL, &source, 4, 0);
    if (surface) surface->Release();
}
}

void __stdcall RenderOutlinedTextSurface(int x, const char *text, int font,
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
        TextOutA(dc, x * 2 + 2, 4, text, length);
        TextOutA(dc, x * 2 - 2, 4, text, length);
        TextOutA(dc, x * 2 + 2, 0, text, length);
        TextOutA(dc, x * 2 - 2, 0, text, length);
        SetTextColor(dc, foreground);
        TextOutA(dc, x * 2, 2, text, length);
    }
    else
    {
        char pair[3] = {0, 0, 0};
        for (int at = 0; at < length; at += 2)
        {
            SetTextColor(dc, shadow);
            pair[0] = text[at]; pair[1] = text[at + 1];
            TextOutA(dc, x * 2 + 2, 4, pair, 2);
            TextOutA(dc, x * 2 - 2, 4, pair, 2);
            TextOutA(dc, x * 2 + 2, 0, pair, 2);
            TextOutA(dc, x * 2 - 2, 0, pair, 2);
            SetTextColor(dc, foreground);
            TextOutA(dc, x * 2, 2, pair, 2);
            x += spacing;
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
    int packed = (color >> 20) & 0xf;
    packed = (packed << 4) | ((color >> 12) & 0xf);
    packed = (packed << 4) | ((color >> 4) & 0xf);
    unsigned short *pixels = static_cast<unsigned short *>(g_TextSurface.pixels);
    for (int offset = 0; offset < static_cast<int>(g_TextSurface.imageBytes); offset += 2, ++pixels)
        *pixels = static_cast<unsigned short>(packed);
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
