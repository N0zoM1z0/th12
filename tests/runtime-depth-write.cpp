#include "RuntimeDepthWrite.hpp"
#include "RenderBatch.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;

namespace
{
struct RuntimeStorage
{
    MainRuntimeView runtime;
    unsigned char tail[0x994 - sizeof(MainRuntimeView)];
    int depthWriteEnabled;
} storage;
typedef char TestLayout[offsetof(RuntimeStorage, depthWriteEnabled)==0x994 ? 1 : -1];
void *methods[119];
struct Device { void **methods; } devices[2];
int batches, states, stageCalls, fvfs;
bool swapDevice, expectCached;
int cachedValue;
D3DRENDERSTATETYPE expectedState;
DWORD expectedValue;
HRESULT result;

HRESULT WINAPI Stage(IDirect3DDevice9 *self,DWORD stage,D3DTEXTURESTAGESTATETYPE,DWORD)
{
    assert(self==g_MainRuntime.d3dDevice && stage==0);
    ++stageCalls;
    return E_FAIL;
}
HRESULT WINAPI Fvf(IDirect3DDevice9 *self,DWORD value)
{
    assert(self==g_MainRuntime.d3dDevice && value==0x144);
    ++fvfs;
    return E_FAIL;
}
HRESULT WINAPI Draw(IDirect3DDevice9 *self,D3DPRIMITIVETYPE primitive,UINT count,const void *data,UINT stride)
{
    assert(self==g_MainRuntime.d3dDevice && primitive==D3DPT_TRIANGLELIST);
    assert(count==2 && data==g_RenderBatch->vertices && stride==28);
    ++batches;
    if(swapDevice)storage.runtime.d3dDevice=devices+1;
    return E_FAIL;
}
HRESULT WINAPI State(IDirect3DDevice9 *self,D3DRENDERSTATETYPE state,DWORD value)
{
    assert(self==storage.runtime.d3dDevice && state==expectedState && value==expectedValue);
    if(expectCached)assert(storage.depthWriteEnabled==cachedValue);
    assert(g_RenderBatch->quadCount==0);
    ++states;
    return result;
}
void Reset(int cache,bool pending)
{
    memset(&storage,0,sizeof(storage));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(g_RenderBatch,0,sizeof(*g_RenderBatch));
    g_MainRuntime.d3dDevice=devices;
    storage.runtime.d3dDevice=devices;
    storage.depthWriteEnabled=cache;
    g_RenderBatch->textureStageMode=1;
    g_RenderBatch->batchStart=g_RenderBatch->vertices;
    g_RenderBatch->nextVertex=g_RenderBatch->vertices+6;
    g_RenderBatch->quadCount=pending?1:0;
    batches=states=stageCalls=fvfs=0;
    swapDevice=pending; expectCached=true;
    expectedState=D3DRS_ZWRITEENABLE; result=E_FAIL;
}
void Check(bool enable,int initial)
{
    Reset(initial,true);
    cachedValue=expectedValue=enable?1:0;
    bool change=initial!=static_cast<int>(expectedValue);
    HRESULT actual=enable?EnableRuntimeDepthWrite(&storage.runtime):DisableRuntimeDepthWrite(&storage.runtime);
    assert(actual==(change?E_FAIL:S_OK));
    assert(storage.depthWriteEnabled==static_cast<int>(expectedValue));
    assert(batches==static_cast<int>(change) && states==static_cast<int>(change));
    assert(stageCalls==(change?2:0) && fvfs==static_cast<int>(change));
    assert(g_RenderBatch->quadCount==(change?0:1));
    if(change)assert(storage.runtime.d3dDevice==devices+1);
}
}
int main()
{
    methods[57]=reinterpret_cast<void *>(State);
    methods[67]=reinterpret_cast<void *>(Stage);
    methods[83]=reinterpret_cast<void *>(Draw);
    methods[89]=reinterpret_cast<void *>(Fvf);
    devices[0].methods=devices[1].methods=methods;
    g_RenderBatch=static_cast<RenderBatchView *>(calloc(1,sizeof(*g_RenderBatch)));
    assert(g_RenderBatch);
    for(int enable=0;enable<2;++enable)
        for(int initial=-1;initial<=2;++initial)Check(enable!=0,initial);
    Reset(17,true);
    expectedState=D3DRS_FOGENABLE; expectedValue=1; expectCached=false;
    result=S_FALSE;
    assert(FlushAndSetRuntimeRenderState(&storage.runtime,expectedState,expectedValue)==S_FALSE);
    assert(batches==1 && states==1 && storage.depthWriteEnabled==17);
    Reset(17,false);
    expectCached=false; expectedState=D3DRS_ZENABLE; expectedValue=2;
    assert(FlushAndSetRuntimeRenderState(&storage.runtime,expectedState,expectedValue)==E_FAIL);
    assert(!batches && states==1 && storage.depthWriteEnabled==17);
    free(g_RenderBatch);
    return 0;
}
