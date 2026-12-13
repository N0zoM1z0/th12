#include "TextSurfaceFont.hpp"

extern "C" bool __stdcall TextSurfaceFontProbe(TextSurfaceView *self, const char *text,
    int x, int y, int height, HFONT font, COLORREF foreground, COLORREF shadow, int operation)
{
    if (operation)
        return DrawTextSurfaceWithTemporaryFont(self, text, x, y, height, foreground, shadow);
    return DrawTextSurfaceWithFont(self, text, x, y, font, foreground, shadow);
}
