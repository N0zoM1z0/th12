#include "StageSceneObjects.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

struct StageTestRuntimeView
{ MainRuntimeView runtime;unsigned char tail[sizeof(StageRuntimeView)-sizeof(MainRuntimeView)]; };
StageTestRuntimeView g_StageTestRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_StageTestRuntime@@3UStageTestRuntimeView@@A")
RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale=1.0f;
RandomStateView g_TextRandomState;
StageDistortionGateView *g_StageDistortionGate;
namespace
{
struct Object {StageSceneObjectView header;StageScenePrimitiveView commands[3];};
Object objects[4];StageSceneObjectView *table[4];StageSceneInstanceView entries[5];
StageSceneBlobHeaderView header;SceneAnimationVmView vms[8];AnimationSpriteView sprite;
StageSceneStorageView *stage;StageRenderTintView *renderer;
StageMeshView mesh;RenderVertex vertices[12];CameraVector positions[12];
StageDistortionGateView gate;CameraVector normalizedInputs[16];int normalizedCount;
unsigned int executed[32],drawn[32];float scales[32];int executionCount,drawCount,scriptCalls,publishCalls,cullCalls;
int stateWrites,lastState,lastValue,lastDepth;bool lastWasFlush;
bool accentOnScript,changeScale,shrinkCount,keepInstruction,changeStride,rejectSecond,replaceCamera,injectSphere;
CameraVector publishedFirst,publishedLast;
void *deviceMethods[119];struct Device {void **methods;} device;
void Near(float value,float expected,float tolerance=0.0001f){assert(fabs(value-expected)<tolerance);}
HRESULT WINAPI State(IDirect3DDevice9 *,D3DRENDERSTATETYPE state,DWORD value)
{
    assert(lastWasFlush);lastWasFlush=false;++stateWrites;lastState=state;lastValue=value;
    if(state==D3DRS_ZWRITEENABLE)lastDepth=value;return S_OK;
}
HRESULT WINAPI Viewport(IDirect3DDevice9 *,const D3DVIEWPORT9 *value)
{assert(value==&StageRuntime(&g_MainRuntime).activeCamera->viewport);return S_OK;}
HRESULT WINAPI Transform(IDirect3DDevice9 *,D3DTRANSFORMSTATETYPE,const D3DMATRIX *){return S_OK;}
HRESULT WINAPI Clear(IDirect3DDevice9 *,DWORD,const D3DRECT *,DWORD,D3DCOLOR,float,DWORD){return S_OK;}
void SetupCamera()
{
    StagePerspectiveCameraView &camera=StageCamera(stage);memset(&camera,0,sizeof(camera));
    StageCameraVectorsView &vectors=*reinterpret_cast<StageCameraVectorsView *>(&camera.view);
    vectors.targetOffset.z=10;vectors.up.y=1;vectors.fieldOfView=0.8f;
    camera.view.viewport.Width=384;camera.view.viewport.Height=448;
    camera.view.offsetX=7;camera.view.offsetY=9;camera.updateOffset.x=5;camera.updateOffset.z=6;
    memset(camera.unknown104,0xa5,sizeof(camera.unknown104));
}
void Reset()
{
    memset(&g_StageTestRuntime,0,sizeof(g_StageTestRuntime));memset(renderer,0,sizeof(*renderer));
    memset(stage,0,sizeof(*stage));memset(objects,0,sizeof(objects));memset(entries,0,sizeof(entries));
    memset(&header,0,sizeof(header));memset(&sprite,0,sizeof(sprite));memset(&mesh,0,sizeof(mesh));
    memset(vertices,0,sizeof(vertices));memset(positions,0,sizeof(positions));
    g_MainRuntime.d3dDevice=&device;g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    for(int i=0;i<12;++i)InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    for(int i=0;i<4;++i)
    {
        table[i]=&objects[i].header;objects[i].header.flags=1;objects[i].commands[0].kind=-1;
        entries[i].objectIndex=-1;
    }
    for(int i=0;i<8;++i){vms[i].Reset();vms[i].id=10+i;}
    for(int i=0;i<8;++i)stage->scriptVms[i].id=100+i;
    for(int i=0;i<3;++i)stage->auxiliaryVms[i].id=200+i;
    stage->data=&header;stage->objects=table;stage->objectVms=vms;
    stage->instances=reinterpret_cast<unsigned char *>(entries);stage->distanceSquared=9610000.0f;
    stage->timer35c0.scale=&g_AnimationTimeScale;SetupCamera();
    StageRuntime(&g_MainRuntime).cameras[2]=StageCamera(stage);
    executionCount=drawCount=scriptCalls=publishCalls=cullCalls=normalizedCount=stateWrites=0;
    lastState=lastValue=lastDepth=-1;lastWasFlush=false;
    accentOnScript=changeScale=shrinkCount=keepInstruction=changeStride=rejectSecond=replaceCamera=injectSphere=false;
    g_AnimationTimeScale=0.5f;g_StageDistortionGate=0;memset(&gate,0,sizeof(gate));
    g_TextRandomState.seed=0x1234;g_TextRandomState.calls=0;
}
void Finish(){for(int i=0;i<12;++i)DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);}
void Primitive(Object &object,int index,short kind,short vm)
{
    StageScenePrimitiveView &command=object.commands[index];memset(&command,0,sizeof(command));
    command.kind=kind;command.vmIndex=vm;command.byteSize=sizeof(command);
}
void ObjectExamples()
{
    Reset();header.objectCount=3;Primitive(objects[0],0,1,0);Primitive(objects[0],1,0,1);objects[0].commands[2].kind=-1;
    Primitive(objects[1],0,0,2);objects[1].commands[1].kind=-1;objects[1].header.flags=0;
    keepInstruction=true;assert(UpdateStageSceneObjects(stage)==0 && executionCount==2);
    assert(executed[0]==10 && executed[1]==11 && (objects[0].header.flags&1));
    assert(!(objects[2].header.flags&1));
    keepInstruction=false;executionCount=0;UpdateStageSceneObjects(stage);assert(executionCount==2 && !(objects[0].header.flags&1));
    header.objectCount=-1;executionCount=0;UpdateStageSceneObjects(stage);assert(!executionCount);Finish();
    Reset();header.objectCount=2;Primitive(objects[0],0,0,0);objects[0].commands[1].kind=-1;
    Primitive(objects[1],0,0,1);objects[1].commands[1].kind=-1;shrinkCount=true;
    UpdateStageSceneObjects(stage);assert(executionCount==1);Finish();
    Reset();header.objectCount=1;stage->objectVms=vms+1;Primitive(objects[0],0,0,-1);
    objects[0].commands[0].byteSize=-8;
    *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(&objects[0])+0x14)=-1;
    UpdateStageSceneObjects(stage);assert(executionCount==1 && executed[0]==10);Finish();
}
void UpdateOrderExamples()
{
    Reset();header.objectCount=1;Primitive(objects[0],0,0,0);objects[0].commands[1].kind=-1;
    accentOnScript=changeScale=true;stage->reset35d8=-1;
    assert(StageSceneUpdateCallback(stage)==1 && scriptCalls==1 && executionCount==12);
    assert(executed[0]==10 && executed[1]==100 && executed[8]==107 && executed[9]==200 && executed[11]==202);
    assert(scales[0]==0.5f && scales[1]==0.25f && scales[9]==1 && scales[10]==3);
    assert(g_AnimationTimeScale==0.875f && !StagePresentation(stage).accent && stage->reset35d8==0);
    assert(StagePresentation(stage).tint==0x00123456 && StageCamera(stage).view.offsetX==0 && StageCamera(stage).view.offsetY==0);
    assert(!StageCamera(stage).updateOffset.x && !StageCamera(stage).updateOffset.z);
    StageCameraVectorsView &camera=*reinterpret_cast<StageCameraVectorsView *>(&stage->camera);
    assert(camera.direction.x==0 && camera.direction.z==1 && camera.targetOffset.x==7);
    assert(memcmp(&StageRuntime(&g_MainRuntime).cameras[2],&StageCamera(stage),0x118)==0);Finish();
    Reset();stage->scriptFlags=4;stage->timer35c0.current=30;StagePresentation(stage).accent=1;stage->reset35d8=0x7fffffff;
    UpdateStageSceneStorage(stage);assert(!scriptCalls && !executionCount && !StagePresentation(stage).accent && stage->reset35d8==static_cast<int>(0x80000000u));Finish();
    Reset();stage->scriptFlags=8;StagePresentation(stage).tint=17;stage->reset35d8=7;
    UpdateStageSceneStorage(stage);assert(!normalizedCount && !scriptCalls && StagePresentation(stage).tint==17 && stage->reset35d8==7);
    stage->scriptFlags=4;stage->timer35c0.current=60;UpdateStageSceneStorage(stage);assert(!normalizedCount && stage->reset35d8==7);Finish();
}
void MeshExamples()
{
    Reset();mesh.rows=2;mesh.columns=2;mesh.positions=positions;mesh.vertices=vertices;
    ResetStageMesh(&mesh,-400,-80,1400,1000);assert(publishCalls==1);
    assert(positions[0].x==-176 && positions[0].y==-64 && vertices[0].u==0 && vertices[0].v==0);
    assert(positions[3].x==1224 && positions[3].y==936 && vertices[3].u>1 && vertices[3].v>1);
    assert(vertices[3].color==0xffffffff && vertices[3].rhw==1 && positions[3].z==0);
    mesh.rows=0;mesh.positions=0;mesh.vertices=0;ResetStageMesh(&mesh,0,0,1,1);assert(publishCalls==1);
    mesh.rows=-1;ResetStageMesh(&mesh,0,0,1,1);assert(publishCalls==2);Finish();
}
void DistortionExamples()
{
    Reset();stage->scriptFlags=4;stage->timer35c0.current=30;stage->bindings=reinterpret_cast<VmBindingBlockView *>(&mesh);
    mesh.rows=3;mesh.columns=4;mesh.positions=positions;mesh.vertices=vertices;StageDistortion(stage).mode=1;
    UpdateStageSceneStorage(stage);assert(publishCalls==1 && publishedFirst.x==32 && publishedFirst.y==16 && publishedLast.y==144);
    Near(vertices[5].x,224.0f+16.0f*static_cast<float>(sin(5.0*0.6684240102767944)));
    Near(vertices[5].y,16.0f+128.0f/3.0f+16.0f*static_cast<float>(sin(-1.4959965944290161)));
    assert(vertices[0].x==32 && vertices[0].y==16 && vertices[0].color==0xc0ffffff);
    Near(StageDistortion(stage).phaseX,0.04908738657832146f);Near(StageDistortion(stage).phaseY,0.039269909262657166f);
    gate.flags=1;g_StageDistortionGate=&gate;float oldPhase=StageDistortion(stage).phaseX;
    UpdateStageSceneStorage(stage);assert(publishCalls==1 && StageDistortion(stage).phaseX==oldPhase && stage->reset35d8==2);Finish();
    Reset();stage->scriptFlags=4;stage->timer35c0.current=30;stage->bindings=reinterpret_cast<VmBindingBlockView *>(&mesh);
    mesh.rows=3;mesh.columns=3;mesh.positions=positions;mesh.vertices=vertices;
    StageDistortion(stage).mode=2;StageDistortion(stage).radius=10;StageDistortion(stage).minimumRadius=9;
    injectSphere=true;g_MainRuntime.flags=0x8000;UpdateStageSceneStorage(stage);
    assert(StageDistortion(stage).radius==8 && publishedFirst.x==214 && publishedFirst.y==230 && publishedLast.x==234 && publishedLast.y==250);
    assert(normalizedCount==3 && normalizedInputs[1].z==2 && normalizedInputs[2].z==1);
    assert(vertices[0].color==0x60ffffff && vertices[1].color==0x60ffffff && !(vertices[2].color&0xff000000));
    assert(vertices[1].y<240 && positions[0].z==0 && positions[1].z==0);
    assert(g_TextRandomState.calls==2 && !g_MainRuntime.criticalDepth[10]);Finish();
}
void LayerExamples()
{
    Reset();header.objectCount=4;rejectSecond=true;replaceCamera=true;
    sprite.width=8;sprite.height=4;vms[0].sprite=vms[1].sprite=&sprite;
    vms[0].flags.value=0x04001000;vms[1].flags.value=0x02000000;
    objects[0].header.layer=2;objects[1].header.layer=2;objects[2].header.layer=-1;objects[3].header.layer=2;
    Primitive(objects[0],0,0,0);Primitive(objects[0],1,0,1);objects[0].commands[2].kind=-1;
    objects[0].commands[0].offset.x=1;objects[0].commands[0].scaleX=24;objects[0].commands[0].scaleY=12;
    for(int i=0;i<4;++i){entries[i].objectIndex=i;entries[i].flags=5;entries[i].offset.x=7;entries[i].offset.y=8;entries[i].offset.z=9;}
    entries[4].objectIndex=-1;
    assert(DrawStageSceneLayer(stage,2)==0 && drawCount==2 && cullCalls==3);
    assert(vms[0].offset.x==8 && vms[0].scaleX==3 && vms[0].scaleY==3 && (vms[0].flags.value&8));
    assert(entries[0].flags==5 && entries[1].flags==4 && entries[2].flags==5 && entries[3].flags==5);
    assert(StageCounters(stage).acceptedObjects==2 && StageCounters(stage).rejectedObjects==1 && StageCounters(stage).drawnPrimitives==2);
    assert((objects[0].header.flags&2) && !(objects[1].header.flags&2) && reinterpret_cast<StageLayerRenderFlagView *>(renderer)->enabled==1);
    assert(lastDepth==1 && !StageRuntime(&g_MainRuntime).fogEnabled);Finish();
    Reset();objects[0].header.layer=0;Primitive(objects[0],0,0,0);Primitive(objects[0],1,0,1);objects[0].commands[2].kind=-1;
    entries[0].objectIndex=0;entries[1].objectIndex=-1;changeStride=true;
    DrawStageSceneLayer(stage,0);assert(drawCount==1 && StageCounters(stage).drawnPrimitives==1);Finish();
    Reset();objects[0].header.layer=3;entries[0].objectIndex=0;entries[1].objectIndex=-1;stage->scriptFlags=1;
    DrawStageSceneStorage(stage);assert(StageCounters(stage).acceptedObjects==1 && StageCounters(stage).drawnPrimitives==0);Finish();
}
}
int __stdcall ExecuteAnimationVm(AnimationVmView *input)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(input);assert(executionCount<32);
    executed[executionCount]=vm->id;scales[executionCount++]=g_AnimationTimeScale;
    vm->instruction=keepInstruction?reinterpret_cast<unsigned char *>(1):0;
    if(shrinkCount && vm->id==10)header.objectCount=0;
    if(changeScale && vm->id==107)g_AnimationTimeScale=0.875f;
    if(changeScale && vm->id==200)g_AnimationTimeScale=3;return 7;
}
int __stdcall ExecuteStageSceneScript(StageSceneStorageView *self)
{
    assert(self==stage);++scriptCalls;if(accentOnScript)StagePresentation(stage).accent=1;
    if(changeScale)g_AnimationTimeScale=0.25f;
    StagePresentation(stage).tint=0x00123456;self->camera.targetOffset.x=7;return -1;
}
void __stdcall PublishStageMesh(StageMeshView *self)
{
    ++publishCalls;if(self->rows>0 && self->columns>0)
    {publishedFirst=self->positions[0];publishedLast=self->positions[self->rows*self->columns-1];}
    if(injectSphere)
    {
        for(int i=0;i<9;++i){self->positions[i].x=500;self->positions[i].y=500;self->positions[i].z=4;}
        self->positions[0].x=225;self->positions[0].y=240;self->positions[0].z=2;
        self->positions[1].x=226;self->positions[1].y=240;self->positions[1].z=3;
    }
}
int __stdcall CullStageSceneObject(const StageSceneObjectView *object,const CameraVector *offset,float distance,const StagePerspectiveCameraView *camera)
{
    assert(distance==9610000 && camera==&StageRuntime(&g_MainRuntime).cameras[2]);++cullCalls;
    for(int i=0;i<4;++i)assert(offset!=&entries[i].offset);
    const_cast<CameraVector *>(offset)->x=999;return rejectSecond && object==&objects[1].header;
}
void __stdcall FlushRenderBatch(RenderBatchView *){lastWasFlush=true;}
int __stdcall DrawSceneAnimationVm(RenderBatchView *,SceneAnimationVmView *vm)
{
    assert(drawCount<32);drawn[drawCount++]=vm->id;
    if(changeStride && vm->id==10)objects[0].commands[0].byteSize=2*sizeof(StageScenePrimitiveView);return 1;
}
void *__stdcall CreateStageTransition(int kind,int duration,int value0,int value1,int value2,int priority)
{assert(kind==3 && duration==30 && !value0 && !value1 && !value2 && priority==11);return 0;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixLookAtLH(D3DMATRIX *out,const CameraVector *,const CameraVector *,const CameraVector *)
{
    memset(out,0,sizeof(*out));if(replaceCamera){StageRuntime(&g_MainRuntime).activeCamera=&StageRuntime(&g_MainRuntime).cameras[1].view;replaceCamera=false;}return out;
}
extern "C" D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(D3DMATRIX *out,float,float,float,float){memset(out,0,sizeof(*out));return out;}
extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *out,const CameraVector *input)
{
    assert(normalizedCount<16);normalizedInputs[normalizedCount++]=*input;
    float length=static_cast<float>(sqrt(input->x*input->x+input->y*input->y+input->z*input->z));
    CameraVector result={0,0,0};if(length){result.x=input->x/length;result.y=input->y/length;result.z=input->z/length;}*out=result;return out;
}
int main()
{
    memset(deviceMethods,0,sizeof(deviceMethods));deviceMethods[43]=reinterpret_cast<void *>(Clear);deviceMethods[44]=reinterpret_cast<void *>(Transform);
    deviceMethods[47]=reinterpret_cast<void *>(Viewport);deviceMethods[57]=reinterpret_cast<void *>(State);device.methods=deviceMethods;
    stage=static_cast<StageSceneStorageView *>(malloc(sizeof(*stage)));renderer=static_cast<StageRenderTintView *>(malloc(sizeof(*renderer)));assert(stage && renderer);
    ObjectExamples();UpdateOrderExamples();MeshExamples();DistortionExamples();LayerExamples();free(renderer);free(stage);return 0;
}
