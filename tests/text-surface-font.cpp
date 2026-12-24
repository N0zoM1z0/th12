#include "TextSurfaceFont.hpp"
#include <assert.h>
#include <string.h>

// These helpers take an explicit workspace without the creator unit.
TextSurfaceView::TextSurfaceView() {}
TextSurfaceView::~TextSurfaceView() {}

// Synthetic face data for the real CRT/GDI fixture, not canonical data.
const char g_FontFaceGothic[] = "Times New Rom";
namespace
{
struct Bitmap
{
    TextSurfaceView view;
    HGDIOBJ old;
    Bitmap()
    {
        memset(&view, 0, sizeof(view));
        BITMAPINFO info;
        memset(&info, 0, sizeof(info));
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = 128;
        info.bmiHeader.biHeight = -64;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        view.width = 128; view.height = 64; view.pitch = 128 * 4;
        view.imageBytes = 64 * view.pitch;
        view.dc = CreateCompatibleDC(0);
        view.bitmap = CreateDIBSection(view.dc, &info, DIB_RGB_COLORS, &view.pixels, 0, 0);
        assert(view.dc && view.bitmap && view.pixels);
        old = SelectObject(view.dc, view.bitmap);
        assert(old);
    }
    ~Bitmap()
    {
        SelectObject(view.dc, old);
        DeleteObject(view.bitmap);
        DeleteDC(view.dc);
    }
    void Clear() { memset(view.pixels, 0, view.imageBytes); }
};
HFONT CreateTestFont(int height)
{
    return CreateFontA(height, 0, 0, 0, 600, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        DEFAULT_QUALITY, FF_MODERN, g_FontFaceGothic);
}
void Expected(Bitmap &bitmap, const char *text, HFONT font, COLORREF foreground, COLORREF shadow)
{
    HDC dc = bitmap.view.dc;
    HGDIOBJ previous = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    if (shadow != static_cast<COLORREF>(-1))
    {
        SetTextColor(dc, shadow);
        // Independent coordinates for x=4, y=3 and a 128x64 workspace.
        RECT rectangles[6] = {
            {4,3,130,65}, {6,3,134,67}, {5,5,133,69},
            {6,3,134,67}, {4,5,132,69}, {6,5,134,69}
        };
        for (int i = 0; i < 6; ++i) DrawTextA(dc, text, -1, rectangles + i, 0);
    }
    SetTextColor(dc, foreground);
    RECT main = {5,4,133,68};
    DrawTextA(dc, text, -1, &main, 0);
    SelectObject(dc, previous);
}
}
int main()
{
    TextSurfaceFontView defaults;
    assert(!defaults.font && defaults.width == 0 && defaults.height == 16 &&
        defaults.weight == 600 && defaults.face.size() == 13 && defaults.face == g_FontFaceGothic);
    Bitmap actual, expected;
    HFONT font = CreateTestFont(18);
    assert(font);
    HGDIOBJ previous = GetCurrentObject(actual.view.dc, OBJ_FONT);
    for (int i = 0; i < 2; ++i)
    {
        actual.Clear(); expected.Clear();
        COLORREF foreground = RGB(180, 210, 240);
        COLORREF shadow = i ? RGB(55, 35, 15) : static_cast<COLORREF>(-1);
        Expected(expected, "TH12 & score", font, foreground, shadow);
        GdiFlush();
        assert(DrawTextSurfaceWithFont(&actual.view, "TH12 & score", 4, 3, font, foreground, shadow));
        GdiFlush();
        assert(!memcmp(actual.view.pixels, expected.view.pixels, actual.view.imageBytes));
        assert(GetCurrentObject(actual.view.dc, OBJ_FONT) == previous);
        assert(GetBkMode(actual.view.dc) == TRANSPARENT && GetTextColor(actual.view.dc) == foreground);
        actual.Clear();
        assert(DrawTextSurfaceWithTemporaryFont(&actual.view, "TH12 & score", 4, 3, 18, foreground, shadow));
        GdiFlush();
        assert(!memcmp(actual.view.pixels, expected.view.pixels, actual.view.imageBytes));
        assert(GetCurrentObject(actual.view.dc, OBJ_FONT) == previous);
    }
    actual.Clear(); expected.Clear();
    SetBkMode(actual.view.dc, OPAQUE);
    SetTextColor(actual.view.dc, RGB(1,2,3));
    assert(!DrawTextSurfaceWithFont(&actual.view, 0, 4, 3, font, 0, 0));
    assert(!DrawTextSurfaceWithTemporaryFont(&actual.view, 0, 4, 3, 18, 0, 0));
    GdiFlush();
    assert(!memcmp(actual.view.pixels, expected.view.pixels, actual.view.imageBytes));
    assert(GetBkMode(actual.view.dc) == OPAQUE && GetTextColor(actual.view.dc) == RGB(1,2,3));
    DeleteObject(font);
    return 0;
}
