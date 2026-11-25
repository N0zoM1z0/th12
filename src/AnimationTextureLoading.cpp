#include "AnimationTextureLoading.hpp"
#include "MainRuntime.hpp"
#include "ResourceFile.hpp"
#include <stdio.h>
#include <stdlib.h>

static __forceinline unsigned int SelectLoadedTextureFormat(unsigned int format)
{
    if (*reinterpret_cast<const unsigned int *>(g_MainRuntime.unknown00c + 0x1f4) & 1)
    {
        D3DFORMAT mapped = g_AnimationTextureFormats[format];
        if (mapped == D3DFMT_A8R8G8B8 || mapped == D3DFMT_UNKNOWN)
            format = 5;
        else if (mapped == D3DFMT_R8G8B8)
            format = 3;
    }
    return format;
}

static __forceinline const AnimationEmbeddedTextureView *EmbeddedTextureHeader(
    const AnimationChunkHeaderView *chunk)
{
    return reinterpret_cast<const AnimationEmbeddedTextureView *>(
        reinterpret_cast<const unsigned char *>(chunk) + chunk->textureOffset);
}

int __stdcall LoadAnimationTextureFile(AnimationDocumentTextureView *texture,
    const char *filename, unsigned int format, D3DCOLOR colorKey)
{
    unsigned int size;
    char path[260];
    format = SelectLoadedTextureFormat(format);
    sprintf(path, g_AnimationPathFormat, filename);
    unsigned char *data = LoadResourceFile(path, &size, 1);
    if (!data)
        return -1;
    texture->sourceSize = size;
    if (D3DXCreateTextureFromFileInMemoryEx(
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice), data, size,
        0, 0, 0, 0, g_AnimationTextureFormats[format], D3DPOOL_MANAGED,
        1, ~0u, colorKey, 0, 0, &texture->texture) != D3D_OK)
    {
        free(data);
        return -1;
    }
    texture->flags &= ~1u;
    FixAnimationTextureTransparentPixels(texture);
    texture->bytesPerPixel = g_AnimationTextureBytesPerPixel[format];
    texture->source = data;
    return 0;
}

int __stdcall UploadAnimationTexture(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format, int hasData)
{
    IDirect3DSurface9 *surface;
    const AnimationChunkHeaderView *chunk;
    const AnimationEmbeddedTextureView *header;
    format = SelectLoadedTextureFormat(format);
    texture->flags &= ~1u;
    texture->sourceSize = size;
    surface = 0;
    texture->texture->GetSurfaceLevel(0, &surface);
    if (!hasData)
    {
        D3DXLoadSurfaceFromFileInMemory(surface, 0, 0, data, size, 0, 1, 0, 0);
    }
    else
    {
        chunk =
            reinterpret_cast<const AnimationChunkHeaderView *>(data);
        header = EmbeddedTextureHeader(chunk);
        RECT source = { 0, 0, EmbeddedTextureHeader(chunk)->width, header->height };
        D3DXLoadSurfaceFromMemory(surface, 0, 0,
            reinterpret_cast<const unsigned char *>(header) + sizeof(*header),
            g_AnimationTextureFormats[header->format],
            header->width * g_AnimationTextureBytesPerPixel[header->format],
            0, &source, 1, 0);
    }
    surface->Release();
    FixAnimationTextureTransparentPixels(texture);
    texture->bytesPerPixel = g_AnimationTextureBytesPerPixel[format];
    return 0;
}

int __stdcall UploadAnimationTextureRegion(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format, int hasData,
    int top)
{
    IDirect3DSurface9 *surface;
    const AnimationChunkHeaderView *chunk;
    const AnimationEmbeddedTextureView *header;
    format = SelectLoadedTextureFormat(format);
    texture->flags &= ~1u;
    texture->sourceSize = size;
    surface = 0;
    texture->texture->GetSurfaceLevel(0, &surface);
    if (!hasData)
    {
        D3DSURFACE_DESC description;
        surface->GetDesc(&description);
        RECT destination = { 0, top, description.Width, description.Height };
        D3DXLoadSurfaceFromFileInMemory(surface, 0, &destination, data, size, 0, 1, 0, 0);
    }
    else
    {
        chunk =
            reinterpret_cast<const AnimationChunkHeaderView *>(data);
        header = EmbeddedTextureHeader(chunk);
        RECT source = { 0, 0, EmbeddedTextureHeader(chunk)->width, header->height };
        RECT destination = { 0, top, header->width, header->height + top };
        D3DXLoadSurfaceFromMemory(surface, 0, &destination,
            reinterpret_cast<const unsigned char *>(header) + sizeof(*header),
            g_AnimationTextureFormats[header->format],
            header->width * g_AnimationTextureBytesPerPixel[header->format],
            0, &source, 1, 0);
    }
    surface->Release();
    FixAnimationTextureTransparentPixels(texture);
    texture->bytesPerPixel = g_AnimationTextureBytesPerPixel[format];
    return 0;
}
