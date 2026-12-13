#include "SceneRawPrimitiveDrawing.hpp"
#include "SceneRendererConstruction.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;

namespace
{
SceneRendererView *renderers[3];
AnimationDrawVmView vm;
AnimationSpriteView sprite;
AnimationDocumentTextureView textures[3];
RenderVertex quad[4];
SceneTransitionVertex diffuse[5];
void *methods[119];
struct Device { void **methods; } devices[3];
struct Event { char kind; unsigned int key, value; const void *device; } events[64];
int eventCount, batches, rawDraws;
bool replaceTexture, replaceRenderer;
D3DPRIMITIVETYPE expectedPrimitive;

RenderBatchView *Batch(int index)
{
    return reinterpret_cast<RenderBatchView *>(renderers[index]);
}
AnimationVmView *VM()
{
    return reinterpret_cast<AnimationVmView *>(&vm);
}
AnimationDrawRendererView *State(int index)
{
    return reinterpret_cast<AnimationDrawRendererView *>(renderers[index]);
}
void Log(char kind, IDirect3DDevice9 *self, unsigned int key, unsigned int value)
{
    assert(self == g_MainRuntime.d3dDevice && eventCount < 64);
    Event &e = events[eventCount++];
    e.kind = kind; e.key = key; e.value = value; e.device = self;
}
HRESULT WINAPI Stage(IDirect3DDevice9 *self, DWORD stage, D3DTEXTURESTAGESTATETYPE key, DWORD value)
{
    assert(!stage);
    Log('T', self, key, value);
    return E_FAIL;
}
HRESULT WINAPI StateChange(IDirect3DDevice9 *self, D3DRENDERSTATETYPE key, DWORD value)
{
    Log('R', self, key, value);
    return E_FAIL;
}
HRESULT WINAPI Fvf(IDirect3DDevice9 *self, DWORD value)
{
    Log('F', self, value, 0);
    return E_FAIL;
}
HRESULT WINAPI Texture(IDirect3DDevice9 *self, DWORD stage, IDirect3DBaseTexture9 *texture)
{
    assert(!stage && texture == textures[replaceTexture ? 2 : 1].texture);
    Log('S', self, 0, 0);
    return E_FAIL;
}
HRESULT WINAPI Draw(IDirect3DDevice9 *self, D3DPRIMITIVETYPE primitive, UINT count,
    const void *vertices, UINT stride)
{
    Log('D', self, primitive, stride);
    if (stride == sizeof(RenderVertex))
    {
        assert(primitive == D3DPT_TRIANGLELIST && count == 2);
        assert(vertices == renderers[batches]->vertices);
        ++batches;
        if (replaceTexture)
        {
            assert(renderers[0]->texture == textures + 1);
            renderers[0]->texture = textures + 2;
        }
    }
    else
    {
        assert(primitive == expectedPrimitive && count == 3 &&
            vertices == diffuse && stride == sizeof(SceneTransitionVertex));
        ++rawDraws;
        if (replaceRenderer)
        {
            g_RenderBatch = Batch(2);
            g_MainRuntime.d3dDevice = devices + 2;
        }
    }
    return E_FAIL;
}
void Reset()
{
    memset(&vm, 0, sizeof(vm));
    memset(&sprite, 0, sizeof(sprite));
    memset(textures, 0, sizeof(textures));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    g_MainRuntime.d3dDevice = devices;
    g_RenderBatch = Batch(0);
    vm.flags = 3;
    vm.color.value = 0xff123456u;
    vm.sprite = &sprite;
    sprite.texture = textures + 1;
    for (int i = 0; i < 3; ++i)
    {
        memset(renderers[i], 0, sizeof(*renderers[i]));
        renderers[i]->texture = textures;
        renderers[i]->textureStageMode = 1;
        renderers[i]->geometry = 1;
        renderers[i]->batchStart = renderers[i]->nextVertex = renderers[i]->vertices;
        textures[i].texture = reinterpret_cast<IDirect3DTexture9 *>(0x12340000 + i * 16);
    }
    eventCount = batches = rawDraws = 0;
    replaceTexture = replaceRenderer = false;
}
void Pending(int index)
{
    renderers[index]->quadCount = 1;
    renderers[index]->nextVertex = renderers[index]->vertices + 6;
}
void CheckQuad(int offset)
{
    const int order[] = {0,1,2,1,2,3};
    for (int i = 0; i < 6; ++i)
        assert(!memcmp(renderers[0]->vertices + offset + i, quad + order[i], sizeof(RenderVertex)));
    assert(renderers[0]->nextVertex == renderers[0]->vertices + offset + 6);
}
void Quad()
{
    for (int gate = 0; gate < 3; ++gate)
    {
        Reset();
        if (gate < 2) vm.flags &= ~(1u << gate);
        else vm.color.bytes.alpha = 0;
        assert(SubmitSceneAnimationQuad(NULL, VM(), NULL) == -1);
        assert(!eventCount && !State(0)->applications);
    }
    Reset();
    renderers[0]->texture = textures + 1;
    assert(SubmitSceneAnimationQuad(Batch(0), VM(), quad) == 0);
    assert(!eventCount && renderers[0]->quadCount == 1 && State(0)->applications == 1);
    CheckQuad(0);

    Reset(); Pending(0);
    renderers[0]->geometry = 3;
    replaceTexture = true;
    assert(SubmitSceneAnimationQuad(Batch(0), VM(), quad) == 0);
    assert(batches == 1 && eventCount == 5 && events[4].kind == 'S');
    assert(renderers[0]->texture == textures + 2 && renderers[0]->geometry == 1);
    assert(renderers[0]->quadCount == 1 && renderers[0]->batchStart == renderers[0]->vertices + 6);
    CheckQuad(6);
}
void Diffuse(bool fan, bool pending, bool replacement)
{
    Reset();
    expectedPrimitive = fan ? D3DPT_TRIANGLEFAN : D3DPT_TRIANGLESTRIP;
    g_RenderBatch = Batch(1);
    renderers[0]->geometry = pending ? 3 : 4;
    if (pending) { Pending(0); Pending(1); }
    replaceRenderer = replacement;
    vm.flags = 0; vm.color.value = 0; // These owners have no visibility gate.
    int result = fan ? DrawSceneDiffuseFan(Batch(0), VM(), diffuse, 5) :
        DrawSceneDiffuseStrip(Batch(0), VM(), diffuse, 5);
    assert(result == 0 && rawDraws == 1 && batches == (pending ? 2 : 0));
    assert(State(0)->applications == 1 && renderers[0]->geometry == 4);
    assert(!renderers[0]->quadCount && !renderers[1]->quadCount);
    int live = replacement ? 2 : 1;
    assert(renderers[live]->geometry == 0xff && renderers[live]->unknown4b5641 == 0xff &&
        renderers[live]->blend == 7 && renderers[live]->unknown4b5643 == 0xff);
    assert(renderers[live]->texture == textures && renderers[live]->textureStageMode == 1);
    assert(renderers[replacement ? 1 : 2]->geometry == 1);
    int start = pending ? 5 : 0;
    const Event setup[] = {{'T',4,2,0},{'T',1,2,0},{'T',5,0,0},{'T',2,0,0}};
    for (int i = 0; i < 4; ++i)
        assert(events[start+i].kind == setup[i].kind && events[start+i].key == setup[i].key &&
            events[start+i].value == setup[i].value);
    int tail = eventCount - 6;
    assert(tail == start + 4 + (pending ? 4 : 0));
    assert(events[tail].kind == 'R' && events[tail].key == D3DRS_ZWRITEENABLE && !events[tail].value);
    assert(events[tail+1].kind == 'D' && events[tail+1].key == expectedPrimitive);
    const Event restore[] = {{'T',4,4,0},{'T',1,4,0},{'T',5,2,0},{'T',2,2,0}};
    for (int i = 0; i < 4; ++i)
        assert(events[tail+2+i].kind == restore[i].kind &&
            events[tail+2+i].key == restore[i].key && events[tail+2+i].value == restore[i].value &&
            events[tail+2+i].device == devices + (replacement ? 2 : 0));
}
}

int main()
{
    for (int i = 0; i < 3; ++i)
    {
        renderers[i] = static_cast<SceneRendererView *>(calloc(1, sizeof(*renderers[i])));
        assert(renderers[i]);
        devices[i].methods = methods;
    }
    methods[57] = reinterpret_cast<void *>(StateChange);
    methods[65] = reinterpret_cast<void *>(Texture);
    methods[67] = reinterpret_cast<void *>(Stage);
    methods[83] = reinterpret_cast<void *>(Draw);
    methods[89] = reinterpret_cast<void *>(Fvf);
    for (int i = 0; i < 4; ++i)
    {
        quad[i].x = static_cast<float>(i); quad[i].rhw = 1;
        quad[i].color = 0xff000000u + i;
    }
    Quad();
    for (int fan = 0; fan < 2; ++fan)
    {
        Diffuse(fan != 0, false, false);
        Diffuse(fan != 0, true, true);
    }
    for (int i = 0; i < 3; ++i) free(renderers[i]);
    return 0;
}
