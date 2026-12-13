#include "StageSceneDrawing.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Reserve the complete observed runtime, including fog at +990. The public
// MainRuntimeView is deliberately partial; this linker alias binds its symbol
// to the first member of real fixture storage, not an executable address anchor.
struct StageTestRuntimeView
{
    MainRuntimeView runtime;
    unsigned char tail[sizeof(StageRuntimeView)-sizeof(MainRuntimeView)];
};
StageTestRuntimeView g_StageTestRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_StageTestRuntime@@3UStageTestRuntimeView@@A")
RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale=1.0f;
namespace
{
struct Event {int kind;unsigned int a,b;};
Event events[512];int count,clearCount,transitionCount,drawCount;
void *deviceMethods[119];struct Device {void **methods;} device;
SceneVmRegistryView *renderer,*replacement;
StageSceneStorageView *stage;
CameraVector eyeSeen,atSeen,upSeen;
float nearSeen,farSeen,aspectSeen,fovSeen;
RenderBatchView *drawRenderer[32];unsigned int drawIds[32];
bool replaceOnLastLayer,callbackClearsLock,mutateOnDraw;
SceneAnimationVmView *callbackNext,*drawNext;
void Record(int kind,unsigned int a=0,unsigned int b=0)
{assert(count<512);events[count].kind=kind;events[count].a=a;events[count].b=b;++count;}
void ClearEvents(){count=clearCount=transitionCount=drawCount=0;}
HRESULT WINAPI State(IDirect3DDevice9 *,D3DRENDERSTATETYPE state,DWORD value)
{assert(count>0 && events[count-1].kind==8);Record(1,state,value);return S_OK;}
HRESULT WINAPI Viewport(IDirect3DDevice9 *,const D3DVIEWPORT9 *viewport)
{assert(viewport==&StageRuntime(&g_MainRuntime).activeCamera->viewport);Record(2,viewport->Width,viewport->Height);return S_OK;}
HRESULT WINAPI Transform(IDirect3DDevice9 *,D3DTRANSFORMSTATETYPE state,const D3DMATRIX *)
{Record(3,state);return S_OK;}
HRESULT WINAPI Clear(IDirect3DDevice9 *,DWORD n,const D3DRECT *rect,DWORD flags,D3DCOLOR color,float z,DWORD stencil)
{
    assert(n==1 && flags==(D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER) && z==1.0f && stencil==0);
    assert(rect->x1==12 && rect->y1==14 && rect->x2==396 && rect->y2==462);
    ++clearCount;Record(4,color);return S_OK;
}
void SetupCamera(StagePerspectiveCameraView &camera)
{
    memset(&camera,0,sizeof(camera));
    StageCameraVectorsView &v=*reinterpret_cast<StageCameraVectorsView *>(&camera.view);
    v.position.x=1;v.position.y=2;v.position.z=3;v.targetOffset.z=10;v.up.y=1;
    v.eyeOffset.x=3;v.eyeOffset.y=2;v.eyeOffset.z=1;v.fieldOfView=0.8f;
    camera.view.viewport.X=12;camera.view.viewport.Y=14;
    camera.view.viewport.Width=384;camera.view.viewport.Height=448;
    camera.view.offsetX=111;camera.view.offsetY=222;
    camera.fogStart=100;camera.fogEnd=200;camera.fogColor=0xff123456;
    memset(camera.unknown104,0x5a,sizeof(camera.unknown104));
}
void Reset()
{
    memset(renderer,0,sizeof(StageRenderTintView));memset(replacement,0,sizeof(StageRenderTintView));
    memset(stage,0,sizeof(*stage));memset(&g_StageTestRuntime,0,sizeof(g_StageTestRuntime));
    g_MainRuntime.d3dDevice=&device;g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    for(int i=0;i<12;++i)InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    SetupCamera(StageCamera(stage));
    for(int i=0;i<3;++i)SetupCamera(StageRuntime(&g_MainRuntime).cameras[i]);
    StageRuntime(&g_MainRuntime).cameras[2].view.offsetX=7;
    StageRuntime(&g_MainRuntime).cameras[2].view.offsetY=9;
    stage->timer35c0.scale=&g_AnimationTimeScale;g_AnimationTimeScale=1;
    replaceOnLastLayer=callbackClearsLock=mutateOnDraw=false;callbackNext=drawNext=0;
    ClearEvents();
}
void Finish(){for(int i=0;i<12;++i)DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);}
int Find(int kind,unsigned int a,int after=-1)
{for(int i=after+1;i<count;++i)if(events[i].kind==kind && events[i].a==a)return i;return -1;}
void CameraExamples()
{
    Reset();StagePerspectiveCameraView &camera=StageRuntime(&g_MainRuntime).cameras[2];
    ApplyStagePerspectiveCamera(&camera);
    assert(eyeSeen.x==4 && eyeSeen.y==4 && eyeSeen.z==4 && atSeen.x==1 && atSeen.y==2 && atSeen.z==13);
    assert(upSeen.y==1 && nearSeen==30 && farSeen==1800 && fovSeen==0.8f && fabs(aspectSeen-384.0f/448.0f)<0.00001f);
    StageCameraVectorsView &v=*reinterpret_cast<StageCameraVectorsView *>(&camera.view);
    assert(v.right.x==-1 && v.right.y==0 && v.right.z==0);
    assert(g_RenderBatch->cameraOffsetX==7 && g_RenderBatch->cameraOffsetY==9);
    assert(Find(3,D3DTS_VIEW)<Find(3,D3DTS_PROJECTION));
    SelectRuntimeCamera(&g_MainRuntime,1);
    assert(StageRuntime(&g_MainRuntime).activeCamera==&StageRuntime(&g_MainRuntime).cameras[1].view);
    assert(StageRuntime(&g_MainRuntime).activeCameraIndex==1 && nearSeen==1 && farSeen==10000);
    // Perspective also accepts a null renderer and still updates the device.
    g_RenderBatch=0;ClearEvents();ApplyStagePerspectiveCamera(&camera);assert(Find(3,D3DTS_VIEW)>=0);Finish();
}
void MainExamples()
{
    Reset();stage->scriptFlags=1;StagePresentation(stage).tint=0x7fabcdef;StagePresentation(stage).drawCount=2;
    stage->drawOffset.x=4;stage->drawOffset.y=5;stage->drawOffset.z=6;replaceOnLastLayer=true;
    // A later VM alone does not open the embedded-VM pass.
    stage->scriptVms[3].sprite=reinterpret_cast<AnimationSpriteView *>(1);
    assert(DrawStageSceneStorage(stage)==1 && !drawCount && clearCount==1);
    assert(StagePresentation(stage).tint==0x00abcdef && StagePresentation(stage).drawCount==3);
    assert(!stage->drawOffset.x && !stage->drawOffset.y && !stage->drawOffset.z);
    assert(StageCamera(stage).view.offsetX==7 && StageCamera(stage).view.offsetY==9);
    assert(StageRuntime(&g_MainRuntime).cameras[2].unknown104[7]==0x5a);
    for(int i=0;i<8;++i)assert(Find(5,i)>=0);
    StageRenderTintView *oldTint=reinterpret_cast<StageRenderTintView *>(renderer),*newTint=reinterpret_cast<StageRenderTintView *>(replacement);
    assert(oldTint->enabled==1 && oldTint->tint==0x7fabcdef && !newTint->enabled && newTint->tint==0x80808080);
    Finish();Reset();stage->scriptFlags=1;stage->scriptVms[0].sprite=reinterpret_cast<AnimationSpriteView *>(1);
    stage->scriptVms[5].sprite=reinterpret_cast<AnimationSpriteView *>(1);stage->scriptVms[0].id=100;stage->scriptVms[5].id=105;
    StagePresentation(stage).accent=1;assert(DrawStageSceneStorage(stage)==1 && drawCount==2);
    assert(drawIds[0]==100 && drawIds[1]==105 && Find(5,0)>Find(6,105));
    assert(reinterpret_cast<StageRenderTintView *>(renderer)->tint==0xff404040);Finish();
    Reset();stage->scriptFlags=8;assert(DrawStageSceneStorage(stage)==1 && !count);Finish();
}
void TransitionExamples()
{
    Reset();stage->scriptFlags=4;stage->reset35d8=33;stage->timer35c0.current=29;
    assert(DrawStageSceneStorage(stage)==1 && transitionCount==1 && stage->timer35c0.current==1 && (stage->scriptFlags&1));
    assert(Find(4,0)>=0);Finish();
    Reset();stage->scriptFlags=4;stage->reset35d8=34;stage->timer35c0.current=30;StagePresentation(stage).tint=0xaabbccdd;
    DrawStageSceneStorage(stage);assert(Find(4,0xff123456)>=0 && !transitionCount && !(stage->scriptFlags&1) && StagePresentation(stage).tint==0x00bbccdd);Finish();
    Reset();stage->scriptFlags=4;stage->timer35c0.current=60;
    DrawStageSceneStorage(stage);assert(!clearCount && Find(3,D3DTS_VIEW)<0);Finish();
}
struct LayerVm:SceneAnimationVmView
{
    void BeforeDraw()
    {
        Record(7,id);if(callbackNext)nextInDrawLayer=callbackNext;
        flags.value|=0x10000000; // Native tests this only before the callback.
        if(callbackClearsLock)g_MainRuntime.flags=0;
    }
};
void LayerExamples()
{
    Reset();LayerVm a,b,c;a.Reset();b.Reset();c.Reset();a.id=1;b.id=2;c.id=3;
    union {void(LayerVm::*member)();unsigned int bits;} callback;callback.member=&LayerVm::BeforeDraw;a.unknown48c=callback.bits;
    a.nextInDrawLayer=&b;b.nextInDrawLayer=&c;renderer->layers[25].nextInDrawLayer=&a;callbackNext=&c;
    g_MainRuntime.flags=0x8000;assert(DrawSceneAnimationLayer(g_RenderBatch,25)==1 && drawCount==2);
    assert(drawIds[0]==1 && drawIds[1]==3 && !g_MainRuntime.criticalDepth[9]);
    ClearEvents();a.flags.value=0;callbackClearsLock=true;
    DrawSceneAnimationLayer(g_RenderBatch,25);assert(g_MainRuntime.criticalDepth[9]==1);
    LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);g_MainRuntime.criticalDepth[9]=0;
    ClearEvents();a.flags.value=0;a.unknown48c=0;a.nextInDrawLayer=&b;callbackNext=0;mutateOnDraw=true;drawNext=&c;
    DrawSceneAnimationLayer(g_RenderBatch,25);assert(drawCount==2 && drawIds[1]==3);
    assert(drawRenderer[0]==reinterpret_cast<RenderBatchView *>(renderer) && drawRenderer[1]==drawRenderer[0]);
    assert(g_RenderBatch==reinterpret_cast<RenderBatchView *>(replacement));Finish();
}
void TimerAndOverlayExamples()
{
    Reset();StageTimerView timer={9,3,3.5f,&g_AnimationTimeScale,0x80};g_AnimationTimeScale=1.005f;
    AddStageTimerOffset(&timer,-1);assert(timer.previous==3 && timer.current==2 && timer.fraction==2.5f && timer.flags==0x80);
    g_AnimationTimeScale=0.5f;timer.fraction=0.25f;AddStageTimerOffset(&timer,-1);assert(timer.previous==2 && timer.current==0 && timer.fraction==-0.25f);

    g_AnimationTimeScale = 1.0f;
    timer.fraction = 16777216.0f;
    AddStageTimerOffset(&timer, 1.0f);
    assert(timer.previous == 0 && timer.current == 16777216 && timer.fraction == 16777216.0f);

    g_AnimationTimeScale = 1.5f;
    timer.fraction = -25165820.0f;
    AddStageTimerOffset(&timer, 16777215.0f);
    assert(timer.previous == 16777216 && timer.current == 2 && timer.fraction == 2.0f);
    assert(timer.scale == &g_AnimationTimeScale && timer.flags == 0x80);

    g_AnimationTimeScale = 0.99f;
    timer.fraction = 0.0f;
    AddStageTimerOffset(&timer, 100.0f);
    assert(timer.previous == 2 && timer.current == 99);
    g_AnimationTimeScale = 1.01f;
    timer.fraction = 0.0f;
    AddStageTimerOffset(&timer, 100.0f);
    assert(timer.previous == 99 && timer.current == 101);
    g_AnimationTimeScale = 0.5f;

    SceneAnimationVmView a,b;a.Reset();b.Reset();a.id=26;b.id=27;
    renderer->layers[26].nextInDrawLayer=&a;renderer->layers[27].nextInDrawLayer=&b;
    stage->scriptFlags=1;StageRuntime(&g_MainRuntime).fogEnabled=1;StagePresentation(stage).accent=1;
    DrawStageSceneOverlay(stage);assert(drawCount==2 && drawIds[0]==26 && drawIds[1]==27);
    assert(Find(6,26)<Find(6,27) && Find(6,27)<Find(5,8));
    for(int i=8;i<12;++i)assert(Find(5,i)>=0);
    assert(!StageRuntime(&g_MainRuntime).fogEnabled && reinterpret_cast<StageRenderTintView *>(renderer)->tint==0xff404040);
    ClearEvents();stage->scriptFlags=7;stage->timer35c0.current=1;stage->timer35c0.fraction=0.25f;stage->timer35c0.scale=&g_AnimationTimeScale;
    DrawStageSceneOverlay(stage);assert(stage->timer35c0.current==0 && stage->timer35c0.previous==1);
    assert(stage->scriptFlags==9 && StagePresentation(stage).tint==0x00ffffff);
    ClearEvents();DrawStageSceneOverlay(stage);assert(!count);Finish();
}
}
void __stdcall FlushRenderBatch(RenderBatchView *self){Record(8,self==reinterpret_cast<RenderBatchView *>(replacement));}
int __stdcall DrawSceneAnimationVm(RenderBatchView *self,SceneAnimationVmView *vm)
{
    assert(drawCount<32);drawRenderer[drawCount]=self;drawIds[drawCount++]=vm->id;Record(6,vm->id);
    if(mutateOnDraw && vm->id==1)
    {vm->nextInDrawLayer=drawNext;g_RenderBatch=reinterpret_cast<RenderBatchView *>(replacement);}return 1;
}
int __stdcall DrawStageSceneLayer(StageSceneStorageView *self,int layer)
{
    assert(self==stage);Record(5,layer);
    if(replaceOnLastLayer && layer==7)g_RenderBatch=reinterpret_cast<RenderBatchView *>(replacement);return 1;
}
void *__stdcall CreateStageTransition(int kind,int duration,int value0,int value1,int value2,int priority)
{assert(kind==3 && duration==30 && !value0 && !value1 && !value2 && priority==11);++transitionCount;return 0;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixLookAtLH(D3DMATRIX *out,const CameraVector *eye,const CameraVector *at,const CameraVector *up)
{eyeSeen=*eye;atSeen=*at;upSeen=*up;memset(out,0,sizeof(*out));return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(D3DMATRIX *out,float fov,float aspect,float nearPlane,float farPlane)
{fovSeen=fov;aspectSeen=aspect;nearSeen=nearPlane;farSeen=farPlane;memset(out,0,sizeof(*out));return out;}
extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *out,const CameraVector *input)
{
    float length=static_cast<float>(sqrt(input->x*input->x+input->y*input->y+input->z*input->z));
    CameraVector value={input->x/length,input->y/length,input->z/length};*out=value;return out;
}
int main()
{
    memset(deviceMethods,0,sizeof(deviceMethods));deviceMethods[43]=reinterpret_cast<void *>(Clear);
    deviceMethods[44]=reinterpret_cast<void *>(Transform);deviceMethods[47]=reinterpret_cast<void *>(Viewport);
    deviceMethods[57]=reinterpret_cast<void *>(State);device.methods=deviceMethods;
    renderer=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(StageRenderTintView)));
    replacement=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(StageRenderTintView)));
    stage=static_cast<StageSceneStorageView *>(malloc(sizeof(StageSceneStorageView)));assert(renderer && replacement && stage);
    CameraExamples();MainExamples();TransitionExamples();LayerExamples();TimerAndOverlayExamples();
    free(stage);free(replacement);free(renderer);return 0;
}
