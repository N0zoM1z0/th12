#include "AsciiTextDrawing.hpp"
#include "StageSceneDrawing.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;

namespace
{
AsciiSceneView *owner;
RenderBatchView *first, *second;
StagePerspectiveCameraView alternate;
void *methods[119];
struct Device { void **methods; } devices[2];
int scenario, phase, flushes, draws, cameraCount, viewportCount;
int drawn[8], cameras[8], previousIndex;
StageRuntimeView &Runtime() { return StageRuntime(&g_MainRuntime); }
AsciiTextQueueFields &Queue() { return *reinterpret_cast<AsciiTextQueueFields *>(owner); }

HRESULT WINAPI Stage(IDirect3DDevice9 *self, DWORD index,
    D3DTEXTURESTAGESTATETYPE state, DWORD value)
{
    assert(self == g_MainRuntime.d3dDevice && !index && phase < 2);
    assert(value == D3DTA_DIFFUSE && state == (phase ? D3DTSS_COLORARG2 : D3DTSS_ALPHAARG2));
    ++phase;
    return E_FAIL;
}
HRESULT WINAPI Format(IDirect3DDevice9 *self, DWORD value)
{
    assert(self == g_MainRuntime.d3dDevice && phase == 2);
    assert(value == (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1));
    ++phase;
    return E_FAIL;
}
HRESULT WINAPI Draw(IDirect3DDevice9 *self, D3DPRIMITIVETYPE kind,
    UINT primitives, const void *vertices, UINT stride)
{
    RenderBatchView *batch = vertices == first->vertices ? first : second;
    assert(self == g_MainRuntime.d3dDevice && phase == 3);
    assert(kind == D3DPT_TRIANGLELIST && primitives == batch->quadCount * 2);
    assert(vertices == batch->vertices && stride == sizeof(RenderVertex));
    if (scenario == 3)
    {
        assert(!flushes && !draws);
        Queue().requests[0].flags = 2;
    }
    ++flushes; phase = 0;
    return E_FAIL;
}
HRESULT WINAPI Viewport(IDirect3DDevice9 *self, const D3DVIEWPORT9 *viewport)
{
    assert(self == g_MainRuntime.d3dDevice && viewport == &Runtime().activeCamera->viewport);
    assert(Runtime().activeCameraIndex == previousIndex);
    if (scenario == 2)
        assert(self == reinterpret_cast<IDirect3DDevice9 *>(devices + 1) &&
            Runtime().activeCamera == &alternate.view);
    Runtime().activeCameraIndex = 88;
    ++viewportCount;
    return E_FAIL;
}
void Reset(int value)
{
    scenario = value; phase = flushes = draws = cameraCount = viewportCount = 0;
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    memset(owner, 0, sizeof(*owner));
    memset(first, 0, sizeof(*first)); memset(second, 0, sizeof(*second));
    first->textureStageMode = second->textureStageMode = 1;
    first->batchStart = first->nextVertex = first->vertices;
    second->batchStart = second->nextVertex = second->vertices;
    g_MainRuntime.d3dDevice = devices; g_RenderBatch = first;
    Runtime().activeCameraIndex = 55;
}
}

// Explicit request-rendering and camera boundaries. The actual pass, overlay,
// callbacks and flush execute; these examples do not implement glyph rendering.
void __stdcall DrawAsciiTextRequest(AsciiSceneView *self, AsciiQueuedText *request)
{
    assert(self == owner && draws < 8);
    int index = request - Queue().requests;
    drawn[draws++] = index;
    if (scenario == 2)
    {
        const int expected[5] = {1, 2, 4, 5, 6};
        const int selected[5] = {55, 1, 0, 0, 0};
        assert(draws <= 5 && index == expected[draws - 1]);
        assert(Runtime().activeCameraIndex == selected[draws - 1]);
        ++first->quadCount;
    }
    else if (scenario == 3)
    {
        assert(index == draws - 1 && Runtime().activeCameraIndex == 1);
        if (!index)
        {
            assert(request->flags == 2 && cameraCount == 1);
            Queue().count = 2;
        }
        else Queue().count = 0;
        ++first->quadCount;
    }
    else
    {
        assert(scenario == 4 && index == draws - 1);
        if (!index)
        {
            assert(Runtime().activeCameraIndex == 55);
            first->quadCount = 9; g_RenderBatch = second;
        }
        else
        {
            assert(g_RenderBatch == second && Runtime().activeCameraIndex == 1);
            second->quadCount = 2;
        }
    }
}
void __stdcall ApplyStagePerspectiveCamera(StagePerspectiveCameraView *camera)
{
    int index = camera == &Runtime().cameras[0] ? 0 : 1;
    assert(camera == &Runtime().cameras[index] && Runtime().activeCamera == &camera->view);
    assert(cameraCount < 8); cameras[cameraCount++] = index;
    previousIndex = Runtime().activeCameraIndex;
    if (scenario == 2)
    {
        Runtime().activeCamera = &alternate.view;
        g_MainRuntime.d3dDevice = devices + 1;
    }
}

int main()
{
    owner = static_cast<AsciiSceneView *>(calloc(1, sizeof(*owner)));
    first = static_cast<RenderBatchView *>(calloc(1, sizeof(*first)));
    second = static_cast<RenderBatchView *>(calloc(1, sizeof(*second)));
    assert(owner && first && second);
    devices[0].methods = devices[1].methods = methods;
    methods[47] = reinterpret_cast<void *>(Viewport); methods[67] = reinterpret_cast<void *>(Stage);
    methods[83] = reinterpret_cast<void *>(Draw); methods[89] = reinterpret_cast<void *>(Format);

    Reset(0); first->quadCount = 1;
    assert(AsciiTextDrawCallback(owner) == 1 && !draws && flushes == 1 && cameraCount == 1 && cameras[0] == 1);
    Reset(1); Queue().count = -1; first->quadCount = 1;
    assert(DrawAsciiTextPass(owner, 1) == 1 && !draws && flushes == 1 && cameraCount == 1 && cameras[0] == 1);

    Reset(2); Queue().count = 7;
    const unsigned int modes[7] = {1, 1, 0, 0, 2, 2, 1};
    for (int i = 0; i < 7; ++i)
    {
        Queue().requests[i].flags = modes[i];
        Queue().requests[i].value128 = (i == 0 || i == 3) ? 0 : 1;
    }
    assert(DrawAsciiTextPass(owner, 1) == 1 && draws == 5 && flushes == 4 && cameraCount == 4);
    assert(cameras[0] == 1 && cameras[1] == 0 && cameras[2] == 0 && cameras[3] == 1);
    assert(viewportCount == cameraCount && !first->quadCount && Runtime().activeCameraIndex == 1);

    Reset(3); Queue().count = 1; first->quadCount = 1;
    Queue().requests[0].value128 = Queue().requests[1].value128 = 7;
    assert(DrawAsciiTextPass(owner, 7) == 1 && draws == 2 && drawn[0] == 0 && drawn[1] == 1);
    assert(!Queue().count && flushes == 1 && cameraCount == 1 && cameras[0] == 1 && first->quadCount == 2);

    Reset(4); Queue().count = 2; Queue().requests[0].flags = 1; second->quadCount = 1;
    assert(DrawAsciiTextPass(owner, 0) == 1 && draws == 2 && flushes == 1 && cameraCount == 1);
    assert(first->quadCount == 9 && !first->drawCalls && second->drawCalls == 1 && second->quadCount == 2);

    Reset(5); first->quadCount = 1;
    assert(AsciiTextOverlayDrawCallback(owner) == 1 && !draws && flushes == 1 && cameraCount == 2);
    assert(cameras[0] == 1 && cameras[1] == 1 && viewportCount == 2 && Runtime().activeCameraIndex == 1);
    free(second); free(first); free(owner);
    return 0;
}
