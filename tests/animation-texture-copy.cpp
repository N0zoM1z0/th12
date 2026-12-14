#include "AnimationTextureCopy.hpp"
#include "AnimationTexture.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;

namespace
{
struct Object { void **methods; int id; };
void *deviceMethods[119], *textureMethods[19], *surfaceMethods[3];
Object device, textures[4], surfaces[4];
AnimationDocumentView files[2];
AnimationDocumentTextureView destinationRows[3], sourceRows[4];
const RECT destinationRect = {3, 5, 31, 47}, sourceRect = {7, 11, 61, 79};
HRESULT destinationResult, sourceResult, copyResult;
bool mutateFlush, mutateGet;
char events[32];
int eventCount;

IDirect3DTexture9 *Texture(int i) { return reinterpret_cast<IDirect3DTexture9 *>(&textures[i]); }
IDirect3DSurface9 *Surface(int i) { return reinterpret_cast<IDirect3DSurface9 *>(&surfaces[i]); }
void Event(char event)
{
    assert(eventCount < sizeof(events)-1);
    events[eventCount++] = event; events[eventCount] = 0;
}
HRESULT WINAPI Stage(IDirect3DDevice9 *self, DWORD stage, D3DTEXTURESTAGESTATETYPE type, DWORD value)
{
    assert(self == reinterpret_cast<IDirect3DDevice9 *>(&device) && stage == 0);
    assert((type == D3DTSS_ALPHAARG2 || type == D3DTSS_COLORARG2) && value == D3DTA_DIFFUSE);
    Event(type == D3DTSS_ALPHAARG2 ? 'A' : 'C'); return D3D_OK;
}
HRESULT WINAPI Fvf(IDirect3DDevice9 *, DWORD fvf)
{
    assert(fvf == (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1));
    Event('F'); return D3D_OK;
}
HRESULT WINAPI Draw(IDirect3DDevice9 *, D3DPRIMITIVETYPE kind, UINT count, const void *vertices, UINT stride)
{
    assert(kind == D3DPT_TRIANGLELIST && count == 2 && vertices == g_RenderBatch->batchStart && stride == sizeof(RenderVertex));
    Event('B');
    if (mutateFlush) destinationRows[2].texture = Texture(2);
    return D3D_OK;
}
HRESULT WINAPI Get(IDirect3DTexture9 *self, UINT level, IDirect3DSurface9 **surface)
{
    int id = reinterpret_cast<Object *>(self)->id;
    assert(level == 0);
    assert(!g_RenderBatch->quadCount && g_RenderBatch->drawCalls == 1);
    if (id == 0 || id == 2)
    {
        Event(id == 0 ? 'D' : 'd');
        if (mutateGet) sourceRows[3].texture = Texture(3);
        if (destinationResult == D3D_OK) *surface = Surface(id);
        return destinationResult;
    }
    assert(id == 1 || id == 3); Event(id == 1 ? 'S' : 's');
    if (sourceResult == D3D_OK) *surface = Surface(id);
    return sourceResult;
}
ULONG WINAPI Release(IDirect3DSurface9 *self)
{
    const int id = reinterpret_cast<Object *>(self)->id;
    assert(id >= 0 && id < 4); Event(id % 2 ? 'Y' : 'X'); return 0;
}
void Reset()
{
    memset(files, 0, sizeof(files));
    memset(destinationRows, 0, sizeof(destinationRows));
    memset(sourceRows, 0, sizeof(sourceRows));
    AnimationDocumentSlotsView *slots = reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
    slots->files[5] = &files[0]; slots->files[9] = &files[1];
    files[0].textures = destinationRows; files[1].textures = sourceRows;
    destinationRows[2].texture = Texture(0); sourceRows[3].texture = Texture(1);
    g_RenderBatch->quadCount = 1; g_RenderBatch->drawCalls = 0;
    g_RenderBatch->textureStageMode = 1;
    g_RenderBatch->batchStart = g_RenderBatch->vertices;
    g_RenderBatch->nextVertex = g_RenderBatch->vertices + 6;
    destinationResult = sourceResult = copyResult = D3D_OK;
    mutateFlush = mutateGet = false;
    eventCount = 0; events[0] = 0;
}
void Copy()
{
    CopyAnimationTextureRect(g_RenderBatch, 5, 2, 9, 3, &destinationRect, &sourceRect);
}
void Check(const char *expected)
{
    assert(strcmp(events, expected) == 0);
    if (eventCount)
    {
        assert(!g_RenderBatch->quadCount && g_RenderBatch->drawCalls == 1);
        assert(g_RenderBatch->batchStart == g_RenderBatch->nextVertex);
    }
    else assert(g_RenderBatch->quadCount == 1 && g_RenderBatch->drawCalls == 0);
}
}

extern "C" HRESULT WINAPI D3DXLoadSurfaceFromSurface(IDirect3DSurface9 *destination,
    const PALETTEENTRY *destinationPalette, const RECT *destinationRegion,
    IDirect3DSurface9 *source, const PALETTEENTRY *sourcePalette,
    const RECT *sourceRegion, DWORD filter, D3DCOLOR key)
{
    Event('T');
    assert(destination == Surface(mutateFlush ? 2 : 0) && source == Surface(mutateGet ? 3 : 1));
    assert(!destinationPalette && !sourcePalette && destinationRegion == &destinationRect && sourceRegion == &sourceRect);
    assert(filter == 0xffffffffu && key == 0);
    return copyResult;
}

int main()
{
    device.methods = deviceMethods;
    deviceMethods[67] = reinterpret_cast<void *>(Stage);
    deviceMethods[83] = reinterpret_cast<void *>(Draw);
    deviceMethods[89] = reinterpret_cast<void *>(Fvf);
    textureMethods[18] = reinterpret_cast<void *>(Get);
    surfaceMethods[2] = reinterpret_cast<void *>(Release);
    for (int i = 0; i < 4; ++i)
    {
        textures[i].methods = textureMethods; textures[i].id = i;
        surfaces[i].methods = surfaceMethods; surfaces[i].id = i;
    }
    g_MainRuntime.d3dDevice = &device;
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, sizeof(RenderBatchView)));
    assert(g_RenderBatch);
    Reset(); destinationRows[2].texture = 0; Copy(); Check("");
    Reset(); sourceRows[3].texture = 0; Copy(); Check("");
    Reset(); destinationResult = S_FALSE; Copy(); Check("ACFBD");
    Reset(); sourceResult = E_FAIL; Copy(); Check("ACFBDSX");
    Reset(); Copy(); Check("ACFBDSTXY");
    Reset(); copyResult = E_FAIL; Copy(); Check("ACFBDSTXY");
    Reset(); mutateFlush = mutateGet = true; Copy(); Check("ACFBdsTXY");
    free(g_RenderBatch);
    return 0;
}
