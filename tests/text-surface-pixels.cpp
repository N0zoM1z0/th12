#include "TextSurfacePixels.hpp"
#include <assert.h>
#include <string.h>


// The pixel helpers use a zeroed workspace without the creator unit.
TextSurfaceView::TextSurfaceView() {}
TextSurfaceView::~TextSurfaceView() {}
TextSurfaceView g_TextSurface;

namespace
{
void Input(D3DFORMAT format, void *pixels, int width, int height, int pitch)
{
    g_TextSurface.format = format; g_TextSurface.pixels = pixels;
    g_TextSurface.width = width; g_TextSurface.height = height; g_TextSurface.pitch = pitch;
}
void Alpha()
{
    unsigned int argb[] = {0x00112233, 0xff445566, 0x808899aa, 0x12345678};
    Input(D3DFMT_A8R8G8B8, argb, 2, 2, 8);
    TextSurfaceView snapshot = g_TextSurface;
    assert(InvertTextSurfaceAlpha(1));
    assert(argb[0] == 0xff112233 && argb[1] == 0x00445566 && argb[2] == 0x808899aa);
    assert(!memcmp(&snapshot, &g_TextSurface, sizeof(snapshot)));
    assert(InvertTextSurfaceAlpha(1) && argb[0] == 0x00112233 && argb[1] == 0xff445566);
    unsigned short a1[] = {0x8001, 0x0001, 0xffff, 0x7fff, 0x2345};
    Input(D3DFMT_A1R5G5B5, a1, 4, 1, 8);
    assert(InvertTextSurfaceAlpha(1));
    assert(!a1[0] && a1[1] == 0x8001 && !a1[2] && a1[3] == 0xffff && a1[4] == 0x2345);
    assert(InvertTextSurfaceAlpha(1) && a1[0] == 0x8000 && !a1[1]); // Cleared transparent RGB is lost.
    unsigned short a4[] = {0x0123, 0xf456, 0x589a, 0x4567};
    Input(D3DFMT_A4R4G4B4, a4, 3, 1, 6);
    assert(InvertTextSurfaceAlpha(1));
    assert(a4[0] == 0xf123 && a4[1] == 0x0456 && a4[2] == 0xa89a && a4[3] == 0x4567);
    assert(InvertTextSurfaceAlpha(1) && a4[0] == 0x0123 && a4[1] == 0xf456);
    assert(InvertTextSurfaceAlpha(-1) && a4[0] == 0x0123);
    Input(D3DFMT_X8R8G8B8, argb, 2, 2, 8);
    assert(!InvertTextSurfaceAlpha(1) && argb[0] == 0x00112233);
    Input(D3DFMT_A8R8G8B8, 0, 2, 2, 8);
    assert(InvertTextSurfaceAlpha(0));
}
void Neighbors32()
{
    const unsigned int initial[] = {0, 0xff0a141e, 0, 0x800a283c, 0x00444444,
        0x010a3c5a, 0, 0xff0a5078, 0};
    unsigned int storage[11]; storage[0] = storage[10] = 0x12345678;
    memcpy(storage + 1, initial, sizeof(initial));
    Input(D3DFMT_A8R8G8B8, storage + 1, 3, 3, 12);
    TextSurfaceView snapshot = g_TextSurface;
    assert(FillTextSurfaceTransparentColors(3));
    const unsigned int expected[] = {0x000a1e2d, 0xff0a141e, 0x000a283c,
        0x800a283c, 0x000a324b, 0x010a3c5a, 0x000a3c5a, 0xff0a5078, 0x000a4669};
    assert(!memcmp(storage + 1, expected, sizeof(expected)));
    assert(storage[0] == 0x12345678 && storage[10] == 0x12345678);
    assert(!memcmp(&snapshot, &g_TextSurface, sizeof(snapshot)));
    memcpy(storage + 1, initial, sizeof(initial));
    assert(FillTextSurfaceTransparentColors(1));
    assert(storage[1] == 0x000a1e2d && storage[3] == 0x000a283c);
    assert(!memcmp(storage + 4, initial + 3, 6 * sizeof(unsigned int))); // Reads the unprocessed next row.
    unsigned int single[] = {0x00445566, 0x01ab2cd3};
    Input(D3DFMT_A8R8G8B8, single, 2, 1, 8);
    assert(FillTextSurfaceTransparentColors(1) && single[0] == 0x00ab2cd3 && single[1] == 0x01ab2cd3);
    single[0] = single[1] = 0x00445566;
    assert(FillTextSurfaceTransparentColors(1) && !single[0] && !single[1]);
}
void Neighbors16()
{
    unsigned short storage[] = {0x1234, 0, 0xf246, 0, 0xf48c, 0x0444,
        0xf6ce, 0, 0xf8a8, 0, 0x1234};
    Input(D3DFMT_A4R4G4B4, storage + 1, 3, 3, 6);
    assert(FillTextSurfaceTransparentColors(3));
    const unsigned short expected[] = {0x0134, 0xf246, 0x0245, 0xf48c,
        0x0245, 0xf6ce, 0x0345, 0xf8a8, 0x0355};
    assert(!memcmp(storage + 1, expected, sizeof(expected)) && storage[0] == 0x1234 && storage[10] == 0x1234);
    unsigned short single[] = {0x0333, 0x1f93};
    Input(D3DFMT_A4R4G4B4, single, 2, 1, 4);
    assert(FillTextSurfaceTransparentColors(1) && single[0] == 0x0741 && single[1] == 0x1f93);
    Input(D3DFMT_A1R5G5B5, single, 2, 1, 4);
    assert(FillTextSurfaceTransparentColors(1) && single[0] == 0x0741); // Unsupported bleed format still returns true.
    Input(D3DFMT_A4R4G4B4, 0, 2, 1, 4);
    assert(FillTextSurfaceTransparentColors(0));
}
}
int main()
{
    Alpha(); Neighbors32(); Neighbors16();
    return 0;
}
