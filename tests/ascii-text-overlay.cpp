#include "AsciiSceneLifetime.hpp"
#include "AsciiSceneCallbacks.hpp"
#include "StageSceneDrawing.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;

namespace
{
RenderBatchView *first, *second;
AsciiSceneView *owner;
StagePerspectiveCameraView alternateCamera;
void *methods[119];
struct Device { void **methods; } devices[2];
int phase, count;
bool replaceCamera;
char events[16];
void Event(char value) { assert(count < 15); events[count++] = value; events[count] = 0; }
StageRuntimeView &Runtime() { return StageRuntime(&g_MainRuntime); }

HRESULT WINAPI Stage(IDirect3DDevice9 *self, DWORD index,
    D3DTEXTURESTAGESTATETYPE state, DWORD value)
{
    assert(self == reinterpret_cast<IDirect3DDevice9 *>(devices) && !index);
    assert(value == D3DTA_DIFFUSE && phase < 2);
    assert(state == (phase ? D3DTSS_COLORARG2 : D3DTSS_ALPHAARG2));
    ++phase;
    return E_FAIL;
}
HRESULT WINAPI Format(IDirect3DDevice9 *self, DWORD value)
{
    assert(self == reinterpret_cast<IDirect3DDevice9 *>(devices) && phase == 2);
    assert(value == (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1));
    ++phase;
    return E_FAIL;
}
HRESULT WINAPI Draw(IDirect3DDevice9 *self, D3DPRIMITIVETYPE kind,
    UINT primitives, const void *vertices, UINT stride)
{
    RenderBatchView *batch = count ? second : first;
    assert(self == reinterpret_cast<IDirect3DDevice9 *>(devices) && phase == 3);
    assert(kind == D3DPT_TRIANGLELIST && primitives == (count ? 4u : 2u));
    assert(vertices == batch->vertices && stride == sizeof(RenderVertex));
    Event('f'); phase = 0;
    return E_FAIL;
}
HRESULT WINAPI Viewport(IDirect3DDevice9 *self, const D3DVIEWPORT9 *viewport)
{
    assert(!strcmp(events, "fDfC") && !phase);
    assert(self == reinterpret_cast<IDirect3DDevice9 *>(devices + (replaceCamera ? 1 : 0)));
    assert(viewport == &Runtime().activeCamera->viewport);
    assert(Runtime().activeCamera == (replaceCamera ? &alternateCamera.view : &Runtime().cameras[1].view));
    assert(Runtime().activeCameraIndex == 99);
    Runtime().activeCameraIndex = 88;
    Event('V');
    return E_FAIL;
}
}

// Explicit unsupplied text-pass and camera boundaries. Flush and the overlay/
// callback execute maintained sources; these examples do not render game text.
int __stdcall DrawAsciiTextPass(AsciiSceneView *self, int pass)
{
    assert(self == owner && pass == 1 && !strcmp(events, "f"));
    assert(first->drawCalls == 1 && !first->quadCount && !second->drawCalls);
    first->quadCount = 7;
    g_RenderBatch = second;
    Event('D');
    return replaceCamera ? -1 : 17;
}
void __stdcall ApplyStagePerspectiveCamera(StagePerspectiveCameraView *camera)
{
    assert(!strcmp(events, "fDf") && camera == &Runtime().cameras[1]);
    assert(Runtime().activeCamera == &camera->view && Runtime().activeCameraIndex == 99);
    assert(!second->quadCount && second->drawCalls == 1);
    if (replaceCamera)
    {
        Runtime().activeCamera = &alternateCamera.view;
        g_MainRuntime.d3dDevice = devices + 1;
    }
    Event('C');
}

int main()
{
    first = static_cast<RenderBatchView *>(calloc(1, sizeof(*first)));
    second = static_cast<RenderBatchView *>(calloc(1, sizeof(*second)));
    // Only a borrowed context is passed; this does not model ASCII construction.
    owner = static_cast<AsciiSceneView *>(calloc(1, sizeof(*owner)));
    assert(first && second && owner);
    devices[0].methods = devices[1].methods = methods;
    methods[47] = reinterpret_cast<void *>(Viewport);
    methods[67] = reinterpret_cast<void *>(Stage);
    methods[83] = reinterpret_cast<void *>(Draw);
    methods[89] = reinterpret_cast<void *>(Format);
    for (int example = 0; example < 2; ++example)
    {
        memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
        memset(first, 0, sizeof(*first)); memset(second, 0, sizeof(*second));
        first->quadCount = 1; second->quadCount = 2;
        first->textureStageMode = second->textureStageMode = 1;
        first->batchStart = first->vertices; second->batchStart = second->vertices;
        first->nextVertex = first->vertices + 6; second->nextVertex = second->vertices + 12;
        g_MainRuntime.d3dDevice = devices; g_RenderBatch = first;
        Runtime().activeCameraIndex = 99;
        replaceCamera = example != 0; phase = count = 0; events[0] = 0;
        int result = example ? AsciiTextOverlayDrawCallback(owner) : DrawAsciiTextOverlay(owner);
        assert(result == 1 && !strcmp(events, "fDfCV") && !phase);
        assert(first->quadCount == 7 && first->drawCalls == 1);
        assert(!second->quadCount && second->drawCalls == 1 && g_RenderBatch == second);
        assert(first->batchStart == first->nextVertex && second->batchStart == second->nextVertex);
        assert(Runtime().activeCameraIndex == 1);
    }
    free(owner); free(second); free(first);
    return 0;
}
