#pragma once
#include "AnimationTexture.hpp"

int __stdcall LoadAnimationTextureFile(AnimationDocumentTextureView *texture,
    const char *filename, unsigned int format, D3DCOLOR colorKey);
int __stdcall UploadAnimationTexture(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format, int hasData);
int __stdcall UploadAnimationTextureRegion(AnimationDocumentTextureView *texture,
    const unsigned char *data, unsigned int size, unsigned int format, int hasData,
    int top);

extern "C" HRESULT WINAPI D3DXLoadSurfaceFromFileInMemory(IDirect3DSurface9 *destination,
    const PALETTEENTRY *destinationPalette, const RECT *destinationRect,
    const void *data, UINT size, const RECT *sourceRect, DWORD filter,
    D3DCOLOR colorKey, D3DXIMAGE_INFO *info);
