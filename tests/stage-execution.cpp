#include "StageSceneMeshConstruction.hpp"
#include "StageSceneControl.hpp"
#include "ChainRegistration.hpp"
#include "AnimationVmExecutionState.hpp"
#include "SceneRendererConstruction.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationRelations.hpp"
#include "SceneTransitionCreation.hpp"
#include "SceneTransitionDrawing.hpp"
#include "RuntimeSceneOwners.hpp"
#include "RenderBatchReset.hpp"
#include <new>
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Actual shared runtime storage includes the Stage command cell at +9c0h.
struct StageExecutionRuntime {MainRuntimeView runtime;unsigned char tail[0xa00-sizeof(MainRuntimeView)];};
StageExecutionRuntime g_StageExecutionRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_StageExecutionRuntime@@3UStageExecutionRuntime@@A")
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
StageDistortionGateView *g_StageDistortionGate;
StageResourceView *g_StagePrimary,*g_StageSecondary;
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1;
RenderVertex g_AnimationQuad[4];
AnimationTemplateVertex g_AnimationTemplateQuad[4];
ChainManagerView *g_ChainManager;
unsigned int g_EndingAuxiliary;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
namespace
{
typedef AnimationVmExecutionView Vm;
struct Command {AnimationVmInstruction header;AnimationVmOperand args[3];};
struct Object {StageSceneObjectView header;StageScenePrimitiveView primitives[2];};
SceneRendererView *renderer;StageSceneStorageView *stage;bool rendererConstructed;
SceneAnimationFileView file;AnimationChunkHeaderView fileHeader;AnimationSpriteView sprite;
AnimationDocumentTextureView texture;unsigned char *scripts[0x52];Command animation[3][4];
StageScriptInstruction stageScript[5];Object objects[2];StageSceneObjectView *objectTable[2];SceneAnimationVmView objectVms[2];
StageSceneBlobHeaderView blob;StageDistortionGateView gate;
void Near(float value,float expected){assert(fabs(value-expected)<0.0001f);}
StageScriptMachineView &State(){return *reinterpret_cast<StageScriptMachineView *>(stage);}
void Program(int index,int marker,bool finish)
{
    Command *c=animation[index];memset(c,0,4*sizeof(*c));
    for(int i=0;i<4;++i)c[i].header.byteSize=sizeof(*c);
    c[0].header.opcode=3;c[0].args[0].integer=0;
    c[1].header.opcode=6;c[1].header.references=1;c[1].args[0].integer=10001;c[1].args[1].integer=marker;
    c[2].header.opcode=48;c[2].args[0].real=10;c[2].args[1].real=20;c[2].args[2].real=30;
    c[3].header.opcode=finish?2:0;c[3].header.time=finish?1:32767;
}
void ClearMesh()
{
    if(stage->bindings)
    {
        stage->bindings->~VmBindingBlockView();operator delete(stage->bindings);stage->bindings=0;
    }
}
void Reset(bool locking)
{
    ClearMesh();
    if(rendererConstructed){renderer->~SceneRendererView();rendererConstructed=false;}
    for(int i=0;i<4096;++i)if(renderer->used[i])renderer->pool[i].~SceneAnimationVmView();
    memset(renderer,0,sizeof(*renderer));memset(stage,0,sizeof(*stage));memset(objects,0,sizeof(objects));
    memset(&blob,0,sizeof(blob));memset(&file,0,sizeof(file));memset(&sprite,0,sizeof(sprite));
    memset(&texture,0,sizeof(texture));memset(scripts,0,sizeof(scripts));memset(stageScript,0,sizeof(stageScript));
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);g_MainRuntime.flags=locking?0x8000:0;
    for(int i=0;i<12;++i)assert(!g_MainRuntime.criticalDepth[i]);
    StageMeshRuntime().enabled=1;StageMeshRuntime().animationFile=&file;
    file.index=4;file.data=&fileHeader;file.sprites=&sprite;file.spriteCount=1;file.scripts=scripts;file.scriptCount=0x52;
    sprite.texture=&texture;sprite.width=8;sprite.height=4;sprite.textureWidth=sprite.textureHeight=32;
    sprite.u1=sprite.v1=sprite.scaleX=sprite.scaleY=1;
    Program(0,111,false);Program(1,222,true);Program(2,333,false);
    scripts[0]=reinterpret_cast<unsigned char *>(animation[0]);scripts[1]=reinterpret_cast<unsigned char *>(animation[1]);
    scripts[0x51]=reinterpret_cast<unsigned char *>(animation[2]);
    stage->animation=&file;stage->data=&blob;stage->objects=objectTable;stage->objectVms=objectVms;
    stage->scriptBase=reinterpret_cast<unsigned char *>(stageScript);State().instruction=stageScript;
    SetStageTimer(&State().scriptTime,0);
    for(int i=0;i<2;++i)
    {
        objectTable[i]=&objects[i].header;objects[i].header.flags=1;
        objects[i].primitives[0].kind=0;objects[i].primitives[0].byteSize=sizeof(StageScenePrimitiveView);
        objects[i].primitives[0].vmIndex=i;objects[i].primitives[1].kind=-1;
        memset(objectVms+i,0,sizeof(objectVms[i]));objectVms[i].Reset();
    }
    StageCameraVectorsView &camera=*reinterpret_cast<StageCameraVectorsView *>(&stage->camera);
    camera.targetOffset.z=10;camera.up.y=1;camera.fieldOfView=0.8f;
    stage->camera.eyeOffset.x=4;stage->camera.eyeOffset.y=5;
    StageCamera(stage).view.offsetX=7;StageCamera(stage).view.offsetY=9;
    g_AnimationTimeScale=1;g_StageDistortionGate=0;memset(&gate,0,sizeof(gate));
    g_TextRandomState.seed=0x5678;g_TextRandomState.calls=0;
}
void ObjectsAndScript(bool locking)
{
    Reset(locking);blob.objectCount=2;
    file.BindScript(objectVms,0);file.BindScript(objectVms+1,1);
    assert(reinterpret_cast<Vm *>(objectVms)->integers[1]==111 && reinterpret_cast<Vm *>(objectVms+1)->integers[1]==222);
    assert(objectVms[0].time.current==1 && objectVms[1].time.current==1);
    stageScript[0].opcode=2;stageScript[0].byteSize=sizeof(StageScriptInstruction);
    stageScript[0].args.values[0]=1;stageScript[0].args.values[1]=2;stageScript[0].args.values[2]=3;
    stageScript[1].opcode=14;stageScript[1].byteSize=sizeof(StageScriptInstruction);stageScript[1].args.words[0]=0;stageScript[1].args.words[1]=0;
    stageScript[2].frame=1;stageScript[2].opcode=13;stageScript[2].byteSize=sizeof(StageScriptInstruction);stageScript[2].args.words[0]=0x12345678;
    stageScript[3].frame=100;stageScript[3].opcode=0;
    assert(UpdateStageSceneStorage(stage)==1 && stage->reset35d8==1);
    assert((objects[0].header.flags&1) && !(objects[1].header.flags&1) && !objectVms[1].instruction);
    assert(objectVms[0].time.current==2 && stage->scriptVms[0].time.current==2);
    assert(reinterpret_cast<Vm *>(stage->scriptVms)->integers[1]==111);
    assert(State().instruction==stageScript+2 && State().scriptTime.current==1);
    assert(reinterpret_cast<SceneVmRegistryView *>(renderer)->executedScripts==3);
    assert(stage->camera.position.x==1 && stage->camera.position.y==2 && stage->camera.position.z==3);
    assert(StageCamera(stage).updateOffset.x==1 && StageCamera(stage).updateOffset.y==2 && StageCamera(stage).updateOffset.z==3);
    assert(!StageCamera(stage).view.offsetX && !StageCamera(stage).view.offsetY);
    assert(!memcmp(&StageRuntime(&g_MainRuntime).cameras[2],&StageCamera(stage),sizeof(StagePerspectiveCameraView)));
    assert(StagePresentation(stage).tint==0x00808080);
    assert(UpdateStageSceneStorage(stage)==1 && State().scriptTime.current==2 && State().instruction==stageScript+3);
    assert(*reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0x9c0)==0x12345678);
    assert(objectVms[0].time.current==3 && stage->scriptVms[0].time.current==3);
    assert(!StageCamera(stage).updateOffset.x && !StageCamera(stage).updateOffset.y);
}
void Strip(StageMeshView *mesh)
{
    for(int row=0;row<mesh->rows-1;++row)for(int column=0;column<mesh->columns;++column)
    {
        const RenderVertex *v=static_cast<RenderVertex *>(mesh->rowVms[row]->generatedVertices)+column*2;
        assert(!memcmp(v,mesh->vertices+row*mesh->columns+column,sizeof(*v)));
        assert(!memcmp(v+1,mesh->vertices+(row+1)*mesh->columns+column,sizeof(*v)));
    }
}
void Mesh(bool locking)
{
    Reset(locking);stageScript[0].opcode=17;stageScript[0].byteSize=sizeof(StageScriptInstruction);stageScript[0].args.words[0]=1;
    assert(UpdateStageSceneStorage(stage)==1);
    StageMeshView *mesh=StageMesh(stage);assert(mesh && mesh->rows==17 && mesh->columns==7);
    assert(renderer->poolCursor==16 && file.unknown130==16 && reinterpret_cast<SceneVmRegistryView *>(renderer)->executedScripts==16);
    for(int i=0;i<16;++i)
    {
        SceneAnimationVmView *vm=mesh->rowVms[i];assert(vm==renderer->pool+i && mesh->ids[i]==vm->id && vm->id==static_cast<unsigned int>(i+1));
        assert(vm->sprite==&sprite && vm->layer==28 && reinterpret_cast<Vm *>(vm)->integers[1]==333);
        assert(StageMeshVm(vm).pointCount==7 && StageMeshVm(vm).mesh==mesh && StageMeshVm(vm).callback==StageMeshVmCallback);
    }
    Near(mesh->positions[0].x,32);Near(mesh->positions[0].y,16);
    Near(mesh->positions[118].x,416);Near(mesh->positions[118].y,144);
    // Reset publishes the baseline before update mutates interior vertices.
    RenderVertex *strip=StageMeshVm(mesh->rowVms[0]).vertices;
    assert(strip[3].x!=mesh->vertices[8].x || strip[3].y!=mesh->vertices[8].y);
    assert(StageMeshVm(mesh->rowVms[0]).callback(mesh->rowVms[0])==0);Strip(mesh);
    float phase=StageDistortion(stage).phaseX;RenderVertex interior=mesh->vertices[8];
    gate.flags=1;g_StageDistortionGate=&gate;
    assert(UpdateStageSceneStorage(stage)==1 && StageDistortion(stage).phaseX==phase);
    assert(!memcmp(&interior,mesh->vertices+8,sizeof(interior)));
    g_StageDistortionGate=0;
    State().instruction=stageScript;stageScript[0].args.words[0]=2;
    assert(UpdateStageSceneStorage(stage)==1);
    mesh=StageMesh(stage);assert(mesh->rows==17 && mesh->columns==17 && renderer->poolCursor==32);
    for(int i=0;i<16;++i)assert(renderer->pool[i].flags.value&0x10000000);
    assert(file.unknown130==32 && reinterpret_cast<SceneVmRegistryView *>(renderer)->executedScripts==32);
    assert(StageDistortion(stage).radius==190 && g_TextRandomState.calls==2);
    assert(StageMeshVm(mesh->rowVms[0]).callback(mesh->rowVms[0])==0);Strip(mesh);
    ClearMesh();for(int i=16;i<32;++i)assert(renderer->pool[i].flags.value&0x10000000);
}
void Gates(bool locking)
{
    Reset(locking);stageScript[0].opcode=14;stageScript[0].byteSize=sizeof(StageScriptInstruction);stageScript[0].args.words[1]=0;
    stage->scriptFlags=8;StagePresentation(stage).tint=7;stage->reset35d8=9;
    assert(UpdateStageSceneStorage(stage)==1 && StagePresentation(stage).tint==7 && stage->reset35d8==9 && !renderer->poolCursor);
    stage->scriptFlags=4;SetStageTimer(&stage->timer35c0,60);
    assert(UpdateStageSceneStorage(stage)==1 && stage->reset35d8==9 && !stage->scriptVms[0].instruction);
    SetStageTimer(&stage->timer35c0,30);
    assert(UpdateStageSceneStorage(stage)==1 && stage->reset35d8==10 && !stage->scriptVms[0].instruction && !State().scriptTime.current);
}
void *deviceMethods[119];struct Device {void **methods;} device;
ChainManagerView manager;StageSceneInstanceView entries[2];
int quads,strips,rectangles;bool drawLocked;StageMeshView *submittedMesh;
HRESULT WINAPI GpuState(IDirect3DDevice9 *,D3DRENDERSTATETYPE,DWORD){assert(!g_MainRuntime.criticalDepth[0]);return E_FAIL;}
HRESULT WINAPI GpuStage(IDirect3DDevice9 *,DWORD,D3DTEXTURESTAGESTATETYPE,DWORD){return E_FAIL;}
HRESULT WINAPI GpuSampler(IDirect3DDevice9 *,DWORD,D3DSAMPLERSTATETYPE,DWORD){return E_FAIL;}
HRESULT WINAPI GpuTexture(IDirect3DDevice9 *,DWORD stage,IDirect3DBaseTexture9 *){assert(!stage);return E_FAIL;}
HRESULT WINAPI GpuShader(IDirect3DDevice9 *,IDirect3DVertexShader9 *shader){assert(!shader);return E_FAIL;}
HRESULT WINAPI GpuFvf(IDirect3DDevice9 *,DWORD fvf){assert(fvf==0x44 || fvf==0x144);return E_FAIL;}
HRESULT WINAPI GpuViewport(IDirect3DDevice9 *,const D3DVIEWPORT9 *value)
{assert(value->Width && value->Height && value->MaxZ>value->MinZ);return E_FAIL;}
HRESULT WINAPI GpuTransform(IDirect3DDevice9 *,D3DTRANSFORMSTATETYPE,const D3DMATRIX *){return E_FAIL;}
HRESULT WINAPI GpuClear(IDirect3DDevice9 *,DWORD count,const D3DRECT *rect,DWORD flags,D3DCOLOR color,float z,DWORD stencil)
{assert(count==1 && rect && flags==(D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER) && !color && z==1 && !stencil);return E_FAIL;}
HRESULT WINAPI GpuDraw(IDirect3DDevice9 *,D3DPRIMITIVETYPE kind,UINT count,const void *data,UINT stride)
{
    assert(!g_MainRuntime.criticalDepth[0] && g_MainRuntime.criticalDepth[9]==(drawLocked?1:0));
    if(stride==sizeof(SceneTransitionVertex))
    {
        assert(kind==D3DPT_TRIANGLESTRIP && count==2);
        const SceneTransitionVertex *v=static_cast<const SceneTransitionVertex *>(data);
        assert(v[0].position.x==32 && v[0].position.y==16 && v[3].position.x==416 && v[3].position.y==464);
        assert(v[0].color==0xff000000);++rectangles;
    }
    else if(kind==D3DPT_TRIANGLELIST)
    {
        assert(stride==sizeof(RenderVertex) && count==2);const RenderVertex *v=static_cast<const RenderVertex *>(data);
        for(int i=0;i<6;++i)assert(v[i].x>200 && v[i].x<250 && v[i].y>200 && v[i].y<260 && v[i].rhw==1);
        ++quads;
    }
    else
    {
        assert(submittedMesh && kind==D3DPT_TRIANGLESTRIP && stride==sizeof(RenderVertex));
        assert(count==static_cast<unsigned int>(submittedMesh->columns*2-2) && strips<submittedMesh->rows-1);
        assert(data==submittedMesh->rowVms[strips]->generatedVertices);
        const RenderVertex *v=static_cast<const RenderVertex *>(data);
        for(int column=0;column<submittedMesh->columns;++column)
        {
            assert(!memcmp(v+column*2,submittedMesh->vertices+strips*submittedMesh->columns+column,sizeof(*v)));
            assert(!memcmp(v+column*2+1,submittedMesh->vertices+(strips+1)*submittedMesh->columns+column,sizeof(*v)));
        }
        ++strips;
    }
    return E_FAIL;
}
void Gpu()
{
    g_MainRuntime.d3dDevice=&device;device.methods=deviceMethods;
    deviceMethods[43]=reinterpret_cast<void *>(GpuClear);deviceMethods[44]=reinterpret_cast<void *>(GpuTransform);
    deviceMethods[47]=reinterpret_cast<void *>(GpuViewport);deviceMethods[57]=reinterpret_cast<void *>(GpuState);
    deviceMethods[65]=reinterpret_cast<void *>(GpuTexture);deviceMethods[67]=reinterpret_cast<void *>(GpuStage);
    deviceMethods[69]=reinterpret_cast<void *>(GpuSampler);deviceMethods[83]=reinterpret_cast<void *>(GpuDraw);
    deviceMethods[89]=reinterpret_cast<void *>(GpuFvf);deviceMethods[92]=reinterpret_cast<void *>(GpuShader);
    D3DVIEWPORT9 &view=StageCamera(stage).view.viewport;view.X=32;view.Y=16;view.Width=384;view.Height=448;view.MinZ=0;view.MaxZ=1;
    stage->camera.eyeOffset.x=stage->camera.eyeOffset.y=0;stage->distanceSquared=9610000;
    memset(entries,0,sizeof(entries));entries[0].objectIndex=entries[1].objectIndex=-1;
    stage->instances=reinterpret_cast<unsigned char *>(entries);
    quads=strips=rectangles=0;drawLocked=false;submittedMesh=0;
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);memset(&manager,0,sizeof(manager));
    manager.updateHead.link.element=&manager.updateHead;manager.drawHead.link.element=&manager.drawHead;g_ChainManager=&manager;
    g_EndingAuxiliary=0;g_SecondaryDialogueSession=0;
    new(renderer) SceneRendererView;rendererConstructed=true;
    assert(manager.updateHead.link.next && manager.drawHead.link.next && renderer->pool[4095].flags.value==7);
    for(int i=0;i<4;++i)assert(g_AnimationQuad[i].rhw==1);
    // Detach the real renderer chains to isolate the Stage and transition inputs.
    if(g_MainRuntime.flags&0x8000){EnterCriticalSection(&g_MainRuntime.criticalSections[0]);++g_MainRuntime.criticalDepth[0];}
    while(manager.updateHead.link.next)UnregisterChainElement(&manager,manager.updateHead.link.next->element);
    while(manager.drawHead.link.next)UnregisterChainElement(&manager,manager.drawHead.link.next->element);
    if(g_MainRuntime.flags&0x8000){LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);--g_MainRuntime.criticalDepth[0];}
    ResetRenderBatchBuffers();
}
void Drawing(bool locking)
{
    Reset(locking);Gpu();blob.objectCount=1;stage->scriptFlags=1;
    assert(UpdateStageSceneStorage(stage)==1);
    animation[0][2].args[0].real=224;animation[0][2].args[1].real=240;animation[0][2].args[2].real=100;
    file.BindScript(objectVms,0);objects[0].header.flags=1;objects[0].header.layer=2;
    objects[0].header.position.z=100;objects[0].header.extents.x=objects[0].header.extents.y=objects[0].header.extents.z=8;
    entries[0].objectIndex=0;
    assert(DrawStageSceneStorage(stage)==1 && quads==1 && !renderer->quadCount);
    assert(StageCounters(stage).acceptedObjects==1 && !StageCounters(stage).rejectedObjects && StageCounters(stage).drawnPrimitives==1);
    entries[0].offset.x=100000;quads=0;
    assert(DrawStageSceneStorage(stage)==1 && !quads && StageCounters(stage).rejectedObjects==1 && !StageCounters(stage).acceptedObjects);

    Reset(locking);Gpu();stage->scriptFlags=1;
    animation[0][2].args[0].real=224;animation[0][2].args[1].real=240;animation[0][2].args[2].real=100;
    CreateSceneAnimationVmId(&file,0,26,0,0);
    assert(UpdateSceneAnimationPrimary(reinterpret_cast<SceneVmRegistryView *>(renderer))==1);
    // Overlay flushes queued quads after the layer's lock has been released.
    drawLocked=false;
    assert(DrawStageSceneOverlay(stage)==1 && quads==1 && renderer->layers[26].nextInDrawLayer);
    assert(!g_MainRuntime.criticalDepth[9]);

    Reset(locking);Gpu();stageScript[0].opcode=17;stageScript[0].byteSize=sizeof(StageScriptInstruction);stageScript[0].args.words[0]=1;
    assert(UpdateStageSceneStorage(stage)==1);submittedMesh=StageMesh(stage);
    assert(UpdateSceneAnimationPrimary(reinterpret_cast<SceneVmRegistryView *>(renderer))==1);
    assert(renderer->layers[28].nextInDrawLayer==submittedMesh->rowVms[0]);
    submittedMesh->vertices[8].x+=17;drawLocked=locking;
    assert(DrawSceneAnimationLayer(g_RenderBatch,28)==1 && strips==16);Strip(submittedMesh);
    ClearMesh();assert(UpdateSceneAnimationPrimary(reinterpret_cast<SceneVmRegistryView *>(renderer))==1);
    assert(!renderer->first && !renderer->layers[28].nextInDrawLayer);
    for(int i=0;i<16;++i)assert(!renderer->used[i] && !renderer->pool[i].generatedVertices);

    Reset(locking);Gpu();stage->scriptFlags=4;SetStageTimer(&stage->timer35c0,0);
    assert(DrawStageSceneStorage(stage)==1 && manager.updateHead.link.next && manager.drawHead.link.next);
    SceneTransitionView *transition=static_cast<SceneTransitionView *>(manager.updateHead.link.next->element->context);
    assert(transition->kind==3 && transition->duration==30 && transition->alpha==255 && !transition->value0 && !transition->value1 && !transition->value2);
    assert(transition->updateChain->priority==14 && transition->drawChain->priority==11);
    assert(ExecuteDrawChain()==1 && rectangles==1);
    assert(DrawStageSceneOverlay(stage)==1 && !stage->timer35c0.current && !(stage->scriptFlags&6) && StagePresentation(stage).tint==0x00ffffff);
    assert(manager.ExecuteUpdateChain()==1 && transition->time.current==1);
    SetStageTimer(&transition->time,30);assert(manager.ExecuteUpdateChain()==1);
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next && !g_MainRuntime.criticalDepth[0]);
}

void ControlChains()
{
    ChainElement **cells[]={&stage->updateChain,&stage->drawChain,&stage->overlayChain};
    ChainCallback callbacks[]={StageSceneUpdateCallback,StageSceneDrawCallback,StageSceneOverlayCallback};
    const int priorities[]={12,2,5};
    for(int i=0;i<3;++i)
    {
        ChainElement *e=new ChainElement;memset(e,0,sizeof(*e));e->SetCallback(callbacks[i]);
        e->context=stage;e->flags=1u|(0x20u<<i);e->link.element=e;*cells[i]=e;
        if(!i)AddToUpdateChain(e,priorities[i]);else AddToDrawChain(e,priorities[i]);
    }
}
void ClearControlChains()
{
    if(g_MainRuntime.flags&0x8000){EnterCriticalSection(&g_MainRuntime.criticalSections[0]);++g_MainRuntime.criticalDepth[0];}
    while(manager.updateHead.link.next)UnregisterChainElement(&manager,manager.updateHead.link.next->element);
    while(manager.drawHead.link.next)UnregisterChainElement(&manager,manager.drawHead.link.next->element);
    if(g_MainRuntime.flags&0x8000){LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);--g_MainRuntime.criticalDepth[0];}
    stage->updateChain=stage->drawChain=stage->overlayChain=0;
}
void Control(bool locking)
{
    Reset(locking);Gpu();g_StagePrimary=reinterpret_cast<StageResourceView *>(stage);ControlChains();
    struct ControlObject {StageSceneObjectView header;StageScenePrimitiveView primitives[3];} inputs[2];
    StageSceneObjectView *table[2]={&inputs[0].header,&inputs[1].header};SceneAnimationVmView vms[3];
    memset(inputs,0,sizeof(inputs));
    for(int i=0;i<3;++i)
    {
        memset(vms+i,0,sizeof(vms[i]));vms[i].Reset();vms[i].offset.x=17.0f+i;vms[i].layer=23+i;
    }
    for(int i=0;i<2;++i)
    {
        inputs[i].header.flags=0xf2;
        for(int j=0;j<3;++j)
        {
            inputs[i].primitives[j].kind=-1;inputs[i].primitives[j].vmIndex=-5;
            inputs[i].primitives[j].byteSize=sizeof(StageScenePrimitiveView);
        }
    }
    inputs[0].primitives[0].kind=1;inputs[0].primitives[0].scriptId=0;
    inputs[0].primitives[1].kind=0;inputs[0].primitives[1].scriptId=1;
    inputs[1].primitives[0].kind=2;inputs[1].primitives[0].scriptId=0;
    blob.objectCount=2;blob.vmCount=3;stage->objects=table;stage->objectVms=vms;
    SetStageTimer(&State().scriptTime,17);stage->instruction=stageScript+4;stage->scriptVms[7].id=55;
    ActivateStageSceneStorage();
    assert(stage->updateChain->flags==0x23 && stage->drawChain->flags==0x43 && stage->overlayChain->flags==0x83);
    assert(inputs[0].header.flags==1 && inputs[1].header.flags==1);
    assert(inputs[0].primitives[0].vmIndex==0 && inputs[0].primitives[1].vmIndex==1 && inputs[1].primitives[0].vmIndex==2);
    assert(inputs[0].primitives[2].vmIndex==-5 && stage->instruction==stageScript);
    assert(State().scriptTime.current==17 && stage->scriptVms[7].id==55 && renderer->poolCursor==0);
    assert(reinterpret_cast<SceneVmRegistryView *>(renderer)->executedScripts==3);
    for(int i=0;i<3;++i)
    {
        assert(vms[i].file==&file && vms[i].sprite==&sprite && vms[i].time.current==1);
        assert(reinterpret_cast<Vm *>(vms+i)->integers[1]==(i==1?222:111));
        assert(vms[i].offset.x==17.0f+i && vms[i].layer==23+i);
    }
    assert(manager.ExecuteUpdateChain()==1 && !vms[1].instruction && vms[0].time.current==2 && vms[2].time.current==2);
    assert(ExecuteDrawChain()==2 && !g_MainRuntime.criticalDepth[0]);
    blob.objectCount=0;stage->instruction=stageScript+4;ActivateStageSceneStorage();
    assert(stage->instruction==stageScript && reinterpret_cast<SceneVmRegistryView *>(renderer)->executedScripts==3);
    blob.objectCount=-1;ActivateStageSceneStorage();assert(reinterpret_cast<SceneVmRegistryView *>(renderer)->executedScripts==3);
    ClearControlChains();stage->objects=objectTable;stage->objectVms=objectVms;

    Reset(locking);Gpu();g_StageSecondary=reinterpret_cast<StageResourceView *>(stage);stage->scriptFlags=0x20;
    BeginRetainedStageSceneTransition();
    assert(stage->scriptFlags==0x22 && stage->timer35c0.current==30 && stage->timer35c0.previous==29 && stage->timer35c0.fraction==30);
    assert(stage->timer35c0.scale==&g_AnimationTimeScale && stage->timer35c0.flags==1);
    SceneTransitionView *fade=static_cast<SceneTransitionView *>(manager.updateHead.link.next->element->context);
    assert(fade->kind==2 && fade->duration==30 && !fade->value0 && !fade->value1 && !fade->value2);
    assert(fade->updateChain->priority==14 && fade->drawChain->priority==11);
    SetStageTimer(&fade->time,30);assert(manager.ExecuteUpdateChain()==1 && fade->alpha==255);
    assert(ExecuteDrawChain()==1 && rectangles==1);
    SetStageTimer(&fade->time,32);assert(manager.ExecuteUpdateChain()==1 && !manager.updateHead.link.next && !manager.drawHead.link.next);
    for(int i=0;i<30;++i)assert(DrawStageSceneOverlay(stage)==1);
    assert(stage->scriptFlags==0x28 && !stage->timer35c0.current && StagePresentation(stage).tint==0x00ffffff);
    assert(DrawStageSceneStorage(stage)==1);

    Reset(locking);Gpu();g_StagePrimary=reinterpret_cast<StageResourceView *>(stage);stage->scriptFlags=0x20;
    BeginPrimaryStageSceneTransition();
    assert(stage->scriptFlags==0x24 && stage->timer35c0.current==60 && stage->timer35c0.previous==59 && stage->timer35c0.fraction==60);
    assert(stage->timer35c0.flags==1 && stage->timer35c0.scale==&g_AnimationTimeScale);
    assert(UpdateStageSceneStorage(stage)==1 && !stage->reset35d8);
    assert(DrawStageSceneOverlay(stage)==1 && stage->timer35c0.current==59);
    assert(UpdateStageSceneStorage(stage)==1 && stage->reset35d8==1);
    SetStageTimer(&stage->timer35c0,29);assert(DrawStageSceneStorage(stage)==1);
    fade=static_cast<SceneTransitionView *>(manager.updateHead.link.next->element->context);
    assert(fade->kind==3 && fade->duration==30 && stage->timer35c0.current==1);
    assert(ExecuteDrawChain()==1 && rectangles==1);
    assert(DrawStageSceneOverlay(stage)==1 && stage->scriptFlags==0x21 && !stage->timer35c0.current);
    SetStageTimer(&fade->time,30);assert(manager.ExecuteUpdateChain()==1);
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
}

}
void RunStageResourceExamples(SceneRendererView *renderer,bool locking);
int main()
{
    renderer=static_cast<SceneRendererView *>(calloc(1,sizeof(*renderer)));stage=static_cast<StageSceneStorageView *>(calloc(1,sizeof(*stage)));assert(renderer && stage);
    for(int i=0;i<12;++i)InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    for(int locking=0;locking<2;++locking){ObjectsAndScript(locking!=0);Mesh(locking!=0);Gates(locking!=0);Drawing(locking!=0);Control(locking!=0);}
    ClearMesh();if(rendererConstructed)renderer->~SceneRendererView();
    else for(int i=0;i<4096;++i)if(renderer->used[i])renderer->pool[i].~SceneAnimationVmView();
    for(int locking=0;locking<2;++locking)RunStageResourceExamples(renderer,locking!=0);
    for(int i=0;i<12;++i)DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);
    free(stage);free(renderer);return 0;
}
