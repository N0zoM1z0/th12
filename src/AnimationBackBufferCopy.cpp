#include "AnimationBackBufferCopy.hpp"
#include "AnimationTexture.hpp"
#include "MainRuntime.hpp"

namespace
{
__forceinline AnimationDocumentTextureView &Texture(RenderBatchView *renderer, const AnimationBackBufferCopyRequest *request)
{
    return reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[request->fileIndex]->textures[request->textureIndex];
}
}

void __stdcall CopyBackBufferToAnimationTexture(RenderBatchView *renderer, const AnimationBackBufferCopyRequest *request)
{
    if (!Texture(renderer, request).texture) return;
    FlushRenderBatch(renderer);
    IDirect3DSurface9 *source, *destination;
    if (static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &source) != D3D_OK) return;
    if (Texture(renderer, request).texture->GetSurfaceLevel(0, &destination) != D3D_OK)
    {
        source->Release();
        return;
    }
    RECT sourceRect, destinationRect;
    sourceRect.left = request->sourceX;
    sourceRect.top = request->sourceY;
    sourceRect.right = request->sourceX + request->sourceWidth;
    sourceRect.bottom = request->sourceY + request->sourceHeight;
    destinationRect.left = request->destinationX;
    destinationRect.top = request->destinationY;
    destinationRect.right = request->destinationX + request->destinationWidth;
    destinationRect.bottom = request->destinationY + request->destinationHeight;
    if (D3DXLoadSurfaceFromSurface(destination, 0, &destinationRect, source, 0, &sourceRect, 2, 0) == D3D_OK)
        Texture(renderer, request).texture->AddDirtyRect(0);
    destination->Release();
    source->Release();
}

void __cdecl FlushAnimationBackBufferCopies()
{
    RenderBatchView *renderer = g_RenderBatch;
    AnimationBackBufferCopyRequest *request = reinterpret_cast<AnimationBackBufferCopyRequest *>(renderer);
    for (int remaining = 4; remaining; ++request, --remaining)
    {
        if (request->fileIndex >= 0)
        {
            CopyBackBufferToAnimationTexture(renderer, request);
            request->fileIndex = -1;
        }
    }
}
