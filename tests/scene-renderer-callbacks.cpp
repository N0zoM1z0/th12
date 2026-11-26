#include "SceneRendererConstruction.hpp"
#include "StageSceneDrawing.hpp"
#include "Chain.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

struct CallbackTestRuntime
{
    MainRuntimeView runtime;
    unsigned char tail[sizeof(StageRuntimeView)-sizeof(MainRuntimeView)];
};
CallbackTestRuntime g_CallbackTestRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_CallbackTestRuntime@@3UCallbackTestRuntime@@A")
RenderBatchView *g_RenderBatch;
namespace
{
struct Event {int kind,a,b;};
enum {Look=1,Perspective,Transform,Viewport,State,Batch,Vm};
Event events[128];int count,mode,draws;
struct Device {void **methods;int id;} deviceA,deviceB;
void *methods[119];
SceneRendererView *context,*a,*b;
SceneAnimationVmView *vms;
RenderBatchView &DrawFields(SceneRendererView *r)
{ return *reinterpret_cast<RenderBatchView *>(r); }
void Record(int kind,int first,int second=0)
{assert(count<128);events[count].kind=kind;events[count].a=first;events[count].b=second;++count;}
int DeviceId(){return static_cast<Device *>(g_MainRuntime.d3dDevice)->id;}
int CameraFor(const void *p,int field)
{
    StageRuntimeView &r=StageRuntime(&g_MainRuntime);
    for(int i=0;i<3;++i)
    {
        const void *value=field==0?static_cast<void *>(&r.cameras[i].view.view):
            (field==1?static_cast<void *>(&r.cameras[i].view.projection):static_cast<void *>(&r.cameras[i].view.viewport));
        if(p==value)return i;
    }
    assert(false);return -1;
}
void SeedBatch(SceneRendererView *r)
{r->quadCount=1;r->batchStart=r->vertices;r->nextVertex=r->vertices+6;}
HRESULT WINAPI SetTransform(IDirect3DDevice9 *self,D3DTRANSFORMSTATETYPE state,const D3DMATRIX *matrix)
{
    int camera=CameraFor(matrix,state==D3DTS_VIEW?0:1);
    Record(Transform,camera,static_cast<Device *>(static_cast<void *>(self))->id);return E_FAIL;
}
HRESULT WINAPI SetViewport(IDirect3DDevice9 *self,const D3DVIEWPORT9 *viewport)
{
    Record(Viewport,CameraFor(viewport,2),static_cast<Device *>(static_cast<void *>(self))->id);
    if(mode==4 || mode==21)SeedBatch(a);
    return E_FAIL;
}
HRESULT WINAPI SetState(IDirect3DDevice9 *,D3DRENDERSTATETYPE state,DWORD value)
{
    Record(State,state,value);
    if(state==D3DRS_FOGENABLE)assert(!value && !StageRuntime(&g_MainRuntime).fogEnabled);
    if(mode==21 && state==D3DRS_ZWRITEENABLE)
    {assert(!value);g_RenderBatch=reinterpret_cast<RenderBatchView *>(b);SeedBatch(b);}
    return E_FAIL;
}
HRESULT WINAPI SetStage(IDirect3DDevice9 *,DWORD stage,D3DTEXTURESTAGESTATETYPE,DWORD)
{assert(!stage);return E_FAIL;}
HRESULT WINAPI SetFvf(IDirect3DDevice9 *,DWORD value)
{assert(value==(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX1));return E_FAIL;}
HRESULT WINAPI DrawBatch(IDirect3DDevice9 *self,D3DPRIMITIVETYPE type,UINT n,const void *data,UINT stride)
{
    assert(type==D3DPT_TRIANGLELIST && n==2 && stride==sizeof(RenderVertex));
    assert(data==a->vertices || data==b->vertices);
    Record(Batch,data==a->vertices?0:1,static_cast<Device *>(static_cast<void *>(self))->id);return E_FAIL;
}
void Reset()
{
    memset(context,0,sizeof(*context));memset(a,0,sizeof(*a));memset(b,0,sizeof(*b));memset(vms,0,32*sizeof(*vms));
    StageRuntimeView &r=StageRuntime(&g_MainRuntime);
    for(int i=0;i<3;++i)
    {
        memset(&r.cameras[i],0,sizeof(r.cameras[i]));
        r.cameras[i].view.viewport.Width=640+32*i;r.cameras[i].view.viewport.Height=480+16*i;
        r.cameras[i].view.offsetX=10.0f+i;r.cameras[i].view.offsetY=20.0f+i;
    }
    for(int i=0;i<32;++i){vms[i].id=i;context->layers[i].nextInDrawLayer=vms+i;}
    a->textureStageMode=b->textureStageMode=1;
    DrawFields(context).cameraOffsetX=123;DrawFields(context).cameraOffsetY=234;
    r.activeCamera=&r.cameras[1].view;r.activeCameraIndex=77;r.fogEnabled=2;
    g_MainRuntime.flags=0x8000;g_MainRuntime.d3dDevice=&deviceA;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(a);count=mode=draws=0;
    assert(!g_MainRuntime.criticalDepth[9]);
}
int Find(int kind,int value)
{for(int i=0;i<count;++i)if(events[i].kind==kind && events[i].a==value)return i;return -1;}
int Total(int kind)
{int n=0;for(int i=0;i<count;++i)if(events[i].kind==kind)++n;return n;}
struct Binding {ChainCallback callback;int layer;};
const Binding bindings[]={
    {SceneRendererDrawLayer0Callback,0},
    {SceneRendererDrawLayer1Callback,1},
    {SceneRendererDrawLayer2Callback,2},
    {SceneRendererDrawLayer3Callback,3},
    {SceneRendererDrawLayer4Callback,4},
    {SceneRendererDrawLayer5Callback,5},
    {SceneRendererDrawLayer6Callback,6},
    {SceneRendererDrawLayer7Callback,7},
    {SceneRendererDrawLayer8Callback,8},
    {SceneRendererDrawLayer9Callback,9},
    {SceneRendererDrawLayer10Callback,10},
    {SceneRendererDrawLayer11Callback,11},
    {SceneRendererDrawLayer12Callback,12},
    {SceneRendererDrawLayer13Callback,13},
    {SceneRendererDrawLayer14Callback,14},
    {SceneRendererDrawLayer15Callback,15},
    {SceneRendererDrawLayer16Callback,16},
    {SceneRendererDrawLayer17Callback,17},
    {SceneRendererDrawLayer18Callback,18},
    {SceneRendererDrawLayer19Callback,19},
    {SceneRendererDrawLayer20Callback,20},
    {SceneRendererDrawLayer21Callback,21},
    {SceneRendererDrawLayer22Callback,22},
    {SceneRendererDrawLayer23Callback,23},
    {SceneRendererDrawLayer24Callback,24},
    {SceneRendererDrawLayer25Callback,25},
    {SceneRendererDrawLayer30Callback,30},
    {SceneRendererDrawLayer31Callback,31},
};
void AllLayers()
{
    for(int i=0;i<28;++i)
    {
        Reset();assert(bindings[i].callback(context)==1 && draws==1);
        assert(Find(Vm,bindings[i].layer)>=0 && !g_MainRuntime.criticalDepth[9]);
    }
}
void Fog(bool enabled)
{
    Reset();mode=4;StageRuntime(&g_MainRuntime).fogEnabled=enabled?2:0;SeedBatch(a);
    assert(SceneRendererDrawLayer4Callback(context)==1 && draws==1);
    assert(Total(Batch)==(enabled?2:1) && Total(State)==(enabled?1:0));
    assert(!StageRuntime(&g_MainRuntime).fogEnabled && StageRuntime(&g_MainRuntime).activeCameraIndex==2);
    assert(a->quadCount==(enabled?0:1));
    if(enabled)assert(Find(State,D3DRS_FOGENABLE)<Find(Vm,4));
}
void OffsetReset()
{
    Reset();DrawFields(a).cameraOffsetX=9;DrawFields(a).cameraOffsetY=10;
    StageRuntime(&g_MainRuntime).cameras[2].view.offsetX=31;
    StageRuntime(&g_MainRuntime).cameras[2].view.offsetY=32;
    assert(SceneRendererDrawLayer20Callback(context)==1 && count==1 && draws==1);
    assert(!DrawFields(a).cameraOffsetX && !DrawFields(a).cameraOffsetY && DrawFields(context).cameraOffsetX==123 && DrawFields(context).cameraOffsetY==234);
    assert(!StageRuntime(&g_MainRuntime).cameras[2].view.offsetX && !StageRuntime(&g_MainRuntime).cameras[2].view.offsetY);
    assert(StageRuntime(&g_MainRuntime).cameras[1].view.offsetX==11 && StageRuntime(&g_MainRuntime).activeCameraIndex==77);
}
void Depth()
{
    Reset();mode=21;assert(SceneRendererDrawLayer21Callback(context)==1 && draws==1);
    assert(Total(Batch)==2 && Total(State)==2 && StageRuntime(&g_MainRuntime).fogEnabled==2);
    assert(Find(Batch,0)<Find(State,D3DRS_ZWRITEENABLE));
    assert(Find(State,D3DRS_ZWRITEENABLE)<Find(Batch,1) && Find(Batch,1)<Find(State,D3DRS_ZFUNC));
    assert(Find(State,D3DRS_ZFUNC)<Find(Vm,21));
    assert(g_RenderBatch==reinterpret_cast<RenderBatchView *>(b) && !a->quadCount && !b->quadCount);
}
void RestoreCamera()
{
    Reset();mode=31;SeedBatch(a);
    assert(SceneRendererDrawLayer31Callback(context)==1 && draws==1);
    assert(Find(Look,0)<Find(Viewport,2) && Find(Viewport,2)<Find(Vm,31));
    assert(Find(Vm,31)<Find(Look,1) && Find(Look,1)<Find(Viewport,1));
    assert(events[Find(Viewport,2)].b==1 && events[Find(Viewport,1)].b==2);
    assert(Total(Batch)==2 && events[Find(Batch,1)].b==2);
    assert(StageRuntime(&g_MainRuntime).activeCamera==&StageRuntime(&g_MainRuntime).cameras[1].view);
    assert(StageRuntime(&g_MainRuntime).activeCameraIndex==1 && StageRuntime(&g_MainRuntime).fogEnabled==2);
    assert(g_RenderBatch==reinterpret_cast<RenderBatchView *>(b) && DrawFields(b).cameraOffsetX==11 && DrawFields(b).cameraOffsetY==21);
}
}
// Explicit lower fixtures: callbacks, real camera preparation, batching and
// layer traversal execute; D3DX numerics and VM dispatch/rendering are supplied.
int __stdcall DrawSceneAnimationVm(RenderBatchView *renderer,SceneAnimationVmView *vm)
{
    assert(renderer==reinterpret_cast<RenderBatchView *>(context) && g_MainRuntime.criticalDepth[9]==1);
    Record(Vm,vm->id,StageRuntime(&g_MainRuntime).activeCameraIndex);++draws;
    if(mode==31)
    {
        assert(vm->id==31 && StageRuntime(&g_MainRuntime).activeCameraIndex==0);
        assert(StageRuntime(&g_MainRuntime).activeCamera==&StageRuntime(&g_MainRuntime).cameras[2].view);
        g_RenderBatch=reinterpret_cast<RenderBatchView *>(b);SeedBatch(b);
        g_MainRuntime.d3dDevice=&deviceB;StageRuntime(&g_MainRuntime).activeCameraIndex=77;
    }
    return 0x12345678;
}
extern "C" D3DMATRIX *WINAPI D3DXMatrixLookAtLH(D3DMATRIX *out,const CameraVector *,const CameraVector *,const CameraVector *)
{
    int i=CameraFor(out,0);Record(Look,i,DeviceId());memset(out,0,sizeof(*out));
    if(mode==31 && i==0)StageRuntime(&g_MainRuntime).activeCamera=&StageRuntime(&g_MainRuntime).cameras[2].view;
    return out;
}
extern "C" D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(D3DMATRIX *out,float,float,float nearPlane,float farPlane)
{assert(nearPlane==1 && farPlane==10000);Record(Perspective,CameraFor(out,1),DeviceId());memset(out,0,sizeof(*out));return out;}
int main()
{
    deviceA.methods=deviceB.methods=methods;deviceA.id=1;deviceB.id=2;
    methods[44]=reinterpret_cast<void *>(SetTransform);methods[47]=reinterpret_cast<void *>(SetViewport);
    methods[57]=reinterpret_cast<void *>(SetState);methods[67]=reinterpret_cast<void *>(SetStage);
    methods[83]=reinterpret_cast<void *>(DrawBatch);methods[89]=reinterpret_cast<void *>(SetFvf);
    context=static_cast<SceneRendererView *>(calloc(1,sizeof(*context)));
    a=static_cast<SceneRendererView *>(calloc(1,sizeof(*a)));b=static_cast<SceneRendererView *>(calloc(1,sizeof(*b)));
    vms=static_cast<SceneAnimationVmView *>(calloc(32,sizeof(*vms)));assert(context && a && b && vms);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    AllLayers();Fog(false);Fog(true);OffsetReset();Depth();RestoreCamera();
    assert(!g_MainRuntime.criticalDepth[9]);DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(context);free(a);free(b);free(vms);return 0;
}
