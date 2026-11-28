#include "TextSurfacePixels.hpp"

bool __stdcall InvertTextSurfaceAlpha(int rows)
{
    int bytes = g_TextSurface.pitch * rows;
    unsigned char *pixels = static_cast<unsigned char *>(g_TextSurface.pixels);
    switch (g_TextSurface.format)
    {
    case D3DFMT_A8R8G8B8:
        for (int offset = 3; offset < bytes; offset += 4)
            pixels[offset] = static_cast<unsigned char>(~pixels[offset]);
        break;
    case D3DFMT_A1R5G5B5:
    {
        unsigned short *pixel = reinterpret_cast<unsigned short *>(pixels);
        for (int offset = 0; offset < bytes; offset += 2, ++pixel)
        {
            *pixel ^= 0x8000;
            if (!(*pixel & 0x8000)) *pixel &= 0x8000;
        }
        break;
    }
    case D3DFMT_A4R4G4B4:
        for (int offset = 1; offset < bytes; offset += 2)
            pixels[offset] ^= 0xf0;
        break;
    default:
        return false;
    }
    return true;
}

namespace
{
struct TextNeighborColors
{
    unsigned int red, green, blue, count;
    __forceinline void Add32(unsigned int pixel)
    {
        if (!(pixel & 0xff000000)) return;
        red += (pixel >> 16) & 0xff;
        green += (pixel >> 8) & 0xff;
        blue += pixel & 0xff;
        ++count;
    }
    __forceinline void Add16(unsigned short pixel)
    {
        if (!(pixel & 0xf000)) return;
        red += (pixel >> 8) & 0xf;
        green += (pixel >> 4) & 0xf;
        blue += pixel & 0xf;
        ++count;
    }
    __forceinline void Average()
    {
        if (count > 1)
        {
            red /= count;
            green /= count;
            blue /= count;
        }
    }
};
}

bool __stdcall FillTextSurfaceTransparentColors(unsigned int rows)
{
    if (g_TextSurface.format == D3DFMT_A8R8G8B8)
    {
        unsigned int *pixel = static_cast<unsigned int *>(g_TextSurface.pixels);
        for (unsigned int row = 0; row < rows; ++row)
        for (unsigned int column = 0; column < static_cast<unsigned int>(g_TextSurface.width); ++column, ++pixel)
        {
            if (*pixel & 0xff000000) continue;
            TextNeighborColors colors = {0, 0, 0, 0};
            if (column) colors.Add32(pixel[-1]);
            if (column < static_cast<unsigned int>(g_TextSurface.width) - 1) colors.Add32(pixel[1]);
            if (row) colors.Add32(pixel[-(g_TextSurface.pitch / 4)]);
            if (row < static_cast<unsigned int>(g_TextSurface.height) - 1)
                colors.Add32(pixel[g_TextSurface.pitch / 4]);
            colors.Average();
            unsigned char *out = reinterpret_cast<unsigned char *>(pixel);
            out[2] = static_cast<unsigned char>(colors.red);
            out[1] = static_cast<unsigned char>(colors.green);
            out[0] = static_cast<unsigned char>(colors.blue);
        }
    }
    else if (g_TextSurface.format == D3DFMT_A4R4G4B4)
    {
        unsigned short *pixel = static_cast<unsigned short *>(g_TextSurface.pixels);
        for (unsigned int row = 0; row < rows; ++row)
        for (unsigned int column = 0; column < static_cast<unsigned int>(g_TextSurface.width); ++column, ++pixel)
        {
            if (*pixel & 0xf000) continue;
            TextNeighborColors colors = {0, 0, 0, 0};
            if (column) colors.Add16(pixel[-1]);
            if (column < static_cast<unsigned int>(g_TextSurface.width) - 1) colors.Add16(pixel[1]);
            if (row) colors.Add16(pixel[-(g_TextSurface.pitch / 2)]);
            if (row < static_cast<unsigned int>(g_TextSurface.height) - 1)
                colors.Add16(pixel[g_TextSurface.pitch / 2]);
            colors.Average();
            *pixel = static_cast<unsigned short>((*pixel & 0xf000) |
                (((colors.red >> 1) & 0xf) << 8) |
                (((colors.green >> 1) & 0xf) << 4) | ((colors.blue >> 1) & 0xf));
        }
    }
    return true;
}
