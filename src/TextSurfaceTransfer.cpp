#include "TextSurfaceTransfer.hpp"
#include <string.h>

bool __stdcall ReadTextSurface(TextSurfaceView *self, IDirect3DSurface9 *surface)
{
    if (!self->bitmap) return false;
    D3DSURFACE_DESC desc;
    surface->GetDesc(&desc);
    RECT rect = {0, 0, self->width, self->height};
    D3DLOCKED_RECT lock;
    // This native readback path does not inspect LockRect's HRESULT.
    surface->LockRect(&lock, &rect, D3DLOCK_READONLY);
    int bytes = self->pitch;
    unsigned char *dest = static_cast<unsigned char *>(self->pixels);
    unsigned char *source = static_cast<unsigned char *>(lock.pBits);
    if (desc.Format == self->format)
        for (int row = 0; row < self->height; ++row)
        {
            memcpy(dest, source, bytes);
            source += lock.Pitch;
            dest += bytes;
        }
    surface->UnlockRect();
    return true;
}

bool __stdcall WriteTextSurface(TextSurfaceView *self, IDirect3DSurface9 *surface)
{
    if (!self->bitmap) return false;
    D3DSURFACE_DESC desc;
    surface->GetDesc(&desc);
    RECT rect = {0, 0, self->width, self->height};
    D3DLOCKED_RECT lock;
    if (surface->LockRect(&lock, &rect, 0)) return false;
    int pitch = lock.Pitch;
    unsigned char *source = static_cast<unsigned char *>(self->pixels);
    unsigned char *dest = static_cast<unsigned char *>(lock.pBits);
    int bytes = self->pitch;
    if (desc.Format == self->format)
        for (int row = 0; row < self->height; ++row)
        {
            memcpy(dest, source, bytes);
            dest += pitch;
            source += bytes;
        }
    surface->UnlockRect();
    return true;
}

bool __stdcall BlendTextSurface(TextSurfaceView *self, int y, IDirect3DSurface9 *surface,
    int x, int width, int height)
{
    if (!self->bitmap) return false;
    D3DSURFACE_DESC desc;
    surface->GetDesc(&desc);
    RECT rect = {0, 0, self->width, self->height};
    D3DLOCKED_RECT lock;
    if (surface->LockRect(&lock, &rect, 0)) return false;
    int destPitch = lock.Pitch;
    int sourcePitch = self->pitch;
    unsigned char *source = static_cast<unsigned char *>(self->pixels);
    if (desc.Format == self->format)
    {
        switch (self->format)
        {
        case D3DFMT_A4R4G4B4:
        {
            unsigned char *dest = static_cast<unsigned char *>(lock.pBits) + y * destPitch + x * 2;
            for (int rows = height; rows > 0; --rows)
            {
                int count = 0;
                for (; count < width; ++count)
                {
                    int green = dest[0] >> 4;
                    int alpha = source[1] >> 4;
                    dest[0] = static_cast<unsigned char>((green + (((source[0] >> 4) - green) * alpha >> 4)) << 4);
                    // Native updates the high nibble first; this reads the
                    // already updated byte, not the original blue nibble.
                    int blue = dest[0] & 15;
                    dest[0] |= static_cast<unsigned char>(blue + (((source[0] & 15) - blue) * alpha >> 4));
                    int red = dest[1] & 15;
                    int combinedAlpha = ((dest[1] >> 2) & 0x3c) + alpha;
                    if (combinedAlpha >= 16) combinedAlpha = 15;
                    dest[1] = static_cast<unsigned char>((combinedAlpha << 4) |
                        (red + (((source[1] & 15) - red) * alpha >> 4)));
                    dest += 2;
                    source += 2;
                }
                source += sourcePitch - count * 2;
                dest += destPitch - count * 2;
            }
            break;
        }
        case D3DFMT_A1R5G5B5:
        {
            unsigned short *dest = reinterpret_cast<unsigned short *>(
                static_cast<unsigned char *>(lock.pBits) + y * destPitch + x * 2);
            for (int rows = height; rows > 0; --rows)
            {
                int count = 0;
                for (; count < width; ++count)
                {
                    unsigned short pixel = *reinterpret_cast<const unsigned short *>(source);
                    if (pixel & 0x8000) *dest = pixel;
                    ++dest;
                    source += 2;
                }
                source += sourcePitch - count * 2;
                dest = reinterpret_cast<unsigned short *>(
                    reinterpret_cast<unsigned char *>(dest) + destPitch - count * 2);
            }
            break;
        }
        case D3DFMT_A8R8G8B8:
        {
            unsigned char *dest = static_cast<unsigned char *>(lock.pBits) + y * destPitch + x * 4;
            for (int rows = height; rows > 0; --rows)
            {
                int count = 0;
                for (; count < width; ++count)
                {
                    int alpha = source[3];
                    int blue = dest[0];
                    dest[0] = static_cast<unsigned char>(blue + ((source[0] - blue) * alpha >> 8));
                    int green = dest[1];
                    dest[1] = static_cast<unsigned char>(green + ((source[1] - green) * alpha >> 8));
                    int red = dest[2];
                    dest[2] = static_cast<unsigned char>(red + ((source[2] - red) * alpha >> 8));
                    dest += 4;
                    source += 4;
                }
                source += sourcePitch - count * 4;
                dest += destPitch - count * 4;
            }
            break;
        }
        default:
            // Preserve the native unsupported-format early exit, which does
            // not reach the shared UnlockRect path.
            return false;
        }
    }
    surface->UnlockRect();
    return true;
}
