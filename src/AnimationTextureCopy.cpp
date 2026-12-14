#include "AnimationTextureCopy.hpp"
#include "AnimationTexture.hpp"

namespace
{
__forceinline AnimationDocumentTextureView &Texture(RenderBatchView *renderer, int file, int texture)
{
    return reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[file]->textures[texture];
}
}

void __stdcall CopyAnimationTextureRect(RenderBatchView *renderer, int destinationFile,
    int destinationTexture, int sourceFile, int sourceTexture,
    const RECT *destinationRect, const RECT *sourceRect)
{
    if (!Texture(renderer, destinationFile, destinationTexture).texture) return;
    if (!Texture(renderer, sourceFile, sourceTexture).texture) return;
    FlushRenderBatch(renderer);
    IDirect3DSurface9 *destination, *source;
    if (Texture(renderer, destinationFile, destinationTexture).texture->GetSurfaceLevel(0, &destination) != D3D_OK)
        return;
    if (Texture(renderer, sourceFile, sourceTexture).texture->GetSurfaceLevel(0, &source) != D3D_OK)
    {
        destination->Release();
        return;
    }
    if (D3DXLoadSurfaceFromSurface(destination, 0, destinationRect, source, 0, sourceRect, -1, 0) != D3D_OK)
    {
        destination->Release();
        source->Release();
        return;
    }
    destination->Release();
    source->Release();
}
