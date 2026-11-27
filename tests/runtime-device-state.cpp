#include "RuntimeDeviceState.hpp"
#include "MainRuntime.hpp"
#include "SceneRendererConstruction.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
namespace
{
struct Event {char kind;unsigned int key,value;};
// Independent native SDK sequence, including float bit representations.
const Event expected[]={
    {'R',7,1},{'R',137,0},{'R',22,1},{'R',27,1},{'R',9,2},
    {'R',19,5},{'R',20,6},{'R',23,8},{'R',171,1},{'R',15,1},
    {'R',24,1},{'R',25,7},{'R',28,1},{'R',38,0x3f800000},{'R',35,0},
    {'R',140,3},{'R',34,0xffa0a0a0},{'R',36,0x447a0000},{'R',37,0x459c4000},{'R',161,0},
    {'T',4,4},{'T',5,2},{'T',6,3},{'T',1,4},{'T',2,2},{'T',3,3},{'T',24,2},{'T',11,0},
    {'S',7,0},{'S',5,2},{'S',6,2},{'S',3,3},{'S',1,1},{'S',2,1}
};
void *methods[119];struct Device {void **methods;} firstDevice,secondDevice;
SceneRendererView *a,*b,*finalRenderer;
int calls;bool replaceDevice;
HRESULT Record(char kind,IDirect3DDevice9 *self,unsigned int key,unsigned int value)
{
    assert(calls<34 && kind==expected[calls].kind && key==expected[calls].key && value==expected[calls].value);
    assert(self==reinterpret_cast<IDirect3DDevice9 *>((replaceDevice && calls)?&secondDevice:&firstDevice));
    if(!calls && replaceDevice)g_MainRuntime.d3dDevice=&secondDevice;
    if(++calls==34)g_RenderBatch=reinterpret_cast<RenderBatchView *>(finalRenderer);
    return E_FAIL;
}
HRESULT WINAPI Render(IDirect3DDevice9 *self,D3DRENDERSTATETYPE key,DWORD value)
{return Record('R',self,key,value);}
HRESULT WINAPI Stage(IDirect3DDevice9 *self,DWORD stage,D3DTEXTURESTAGESTATETYPE key,DWORD value)
{assert(!stage);return Record('T',self,key,value);}
HRESULT WINAPI Sampler(IDirect3DDevice9 *self,DWORD stage,D3DSAMPLERSTATETYPE key,DWORD value)
{assert(!stage);return Record('S',self,key,value);}
void CheckCache(SceneRendererView *renderer,unsigned char fill,bool changed)
{
    unsigned char expectedBytes[24];memset(expectedBytes,fill,sizeof(expectedBytes));
    if(changed)
    {
        memset(expectedBytes+4,0,4);expectedBytes[8]=7;
        expectedBytes[9]=expectedBytes[10]=expectedBytes[12]=0xff;
    }
    assert(!memcmp(reinterpret_cast<unsigned char *>(renderer)+0x4b5638,expectedBytes,sizeof(expectedBytes)));
}
void Example(SceneRendererView *initial,SceneRendererView *final,bool changeDevice)
{
    memset(a,0xa5,sizeof(*a));memset(b,0xb6,sizeof(*b));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));g_MainRuntime.flags=0x12345678;
    g_MainRuntime.d3dDevice=&firstDevice;g_RenderBatch=reinterpret_cast<RenderBatchView *>(initial);
    finalRenderer=final;calls=0;replaceDevice=changeDevice;
    InitializeRuntimeDeviceState();
    assert(calls==34 && g_MainRuntime.flags==0x12345678);
    CheckCache(a,0xa5,final==a);CheckCache(b,0xb6,final==b);
}
}
int main()
{
    a=static_cast<SceneRendererView *>(malloc(sizeof(*a)));b=static_cast<SceneRendererView *>(malloc(sizeof(*b)));assert(a && b);
    firstDevice.methods=secondDevice.methods=methods;
    methods[57]=reinterpret_cast<void *>(Render);methods[67]=reinterpret_cast<void *>(Stage);methods[69]=reinterpret_cast<void *>(Sampler);
    Example(a,a,false);Example(a,b,true);Example(0,a,true);Example(a,0,true);
    free(a);free(b);return 0;
}
