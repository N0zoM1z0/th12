#include "TextSurfaceFont.hpp"

bool __stdcall DrawTextSurfaceWithFont(TextSurfaceView *self, const char *text,
    int x, int y, HFONT font, COLORREF foreground, COLORREF shadow)
{
    if (!text) return false;
    int width = self->width, height = self->height;
    HDC dc = self->dc;
    HGDIOBJ previous = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    if (shadow != static_cast<COLORREF>(-1))
    {
        SetTextColor(dc, shadow);
        RECT first = {x, y, x + width - 2, y + height - 2};
        DrawTextA(dc, text, -1, &first, 0);

        int right = x + width, bottom = y + height;
        RECT second = {x + 2, y, right + 2, bottom};
        RECT third = {x + 1, y + 2, right + 1, bottom + 2};
        RECT fourth = {x + 2, y, right + 2, bottom};
        RECT fifth = {x, y + 2, right, bottom + 2};
        RECT sixth = {x + 2, y + 2, right + 2, bottom + 2};
        DrawTextA(dc, text, -1, &second, 0);
        DrawTextA(dc, text, -1, &third, 0);
        DrawTextA(dc, text, -1, &fourth, 0);
        DrawTextA(dc, text, -1, &fifth, 0);
        DrawTextA(dc, text, -1, &sixth, 0);
    }
    SetTextColor(dc, foreground);
    RECT main = {x + 1, y + 1, x + width + 1, y + height + 1};
    DrawTextA(dc, text, -1, &main, 0);
    SelectObject(dc, previous);
    return true;
}
