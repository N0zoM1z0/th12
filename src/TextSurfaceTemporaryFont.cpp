#include "TextSurfaceFont.hpp"

bool __stdcall DrawTextSurfaceWithTemporaryFont(TextSurfaceView *self, const char *text,
    int x, int y, int height, COLORREF foreground, COLORREF shadow)
{
    TextSurfaceFontView font;
    font.width = 0;
    font.height = height;
    if (font.font)
    {
        DeleteObject(font.font);
        font.font = 0;
    }
    font.font = CreateFontA(font.height, font.width, 0, 0, font.weight,
        FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FF_MODERN,
        font.face.c_str());
    return DrawTextSurfaceWithFont(self, text, x, y, font.font, foreground, shadow);
}
