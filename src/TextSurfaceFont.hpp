#pragma once
#include "TextSurface.hpp"
#include <string>

// Scoped GDI font owner, independent of the persistent text resource fonts.
struct TextSurfaceFontView
{
    TextSurfaceFontView();
    ~TextSurfaceFontView()
    {
        if (font)
        {
            DeleteObject(font);
            font = 0;
        }
    }
    HFONT font;
    int width, height;
    std::string face;
    int weight;
};
typedef char TextSurfaceFontLayout[(
    offsetof(TextSurfaceFontView, face) == 0xc &&
    offsetof(TextSurfaceFontView, weight) == 0x28 &&
    sizeof(TextSurfaceFontView) == 0x2c) ? 1 : -1];

bool __stdcall DrawTextSurfaceWithFont(TextSurfaceView *self, const char *text,
    int x, int y, HFONT font, COLORREF foreground, COLORREF shadow);
bool __stdcall DrawTextSurfaceWithTemporaryFont(TextSurfaceView *self, const char *text,
    int x, int y, int height, COLORREF foreground, COLORREF shadow);
