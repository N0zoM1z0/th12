#include "SceneRendererConstruction.hpp"
#include "AnimationVmExecutionState.hpp"
#include "StageSceneDrawing.hpp"
#include "ProjectedAnimation.hpp"
#include "FoggedAnimation.hpp"
#include "AsciiSceneLifetime.hpp"
#include "Chain.hpp"
#include "RenderBatchReset.hpp"
#include "ScenePrimitives.hpp"
#include "SceneRendererWorldBuffer.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>

struct RendererTestRuntime
{
    MainRuntimeView prefix;
    unsigned char tail[sizeof(StageRuntimeView)-sizeof(MainRuntimeView)];
};
RendererTestRuntime g_RendererTestRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_RendererTestRuntime@@3URendererTestRuntime@@A")
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
AsciiSceneView *g_AsciiScene;
RandomStateView g_PrimaryRandomState = {0x1234,0,0},g_TextRandomState = {0x5678,0,0};
CameraVector g_AnimationExternalVector = {0,0,0};
float g_AnimationTimeScale = 1.0f;
RenderVertex g_AnimationQuad[4];
AnimationTemplateVertex g_AnimationTemplateQuad[4];
SceneWorldQuadTemplateVertex g_WorldQuadTemplate[4];

namespace
{
SceneRendererView *renderer;
void *methods[119];struct Device {void **methods;} device;
int shaders,batches,looks,perspectives,viewports,transforms,releases;
unsigned int releasedIds[2];
RenderVertex submitted[6];
bool drawingFamily;
D3DPRIMITIVETYPE familyKind;
unsigned int familyCount,familyStride,familyVertices;
const unsigned char *familyData;
int familyCalls;
unsigned char familyOutput[2][8*sizeof(RenderVertex)];
bool quadFamily,worldSubmission;
int projects,vectorTransforms,rotations,multiplies,worldDraws,streams,bufferReleases;
float projectionDepth=0.5f;
void *bufferMethods[14];struct Buffer {void **methods;} worldBuffer;
SceneWorldQuadVertex upload[4];
D3DMATRIX worldMatrix;
int Count(ChainNode *head)
{int n=0;for(ChainNode *p=head->next;p;p=p->next)++n;return n;}
void Identity(D3DMATRIX *matrix)
{memset(matrix,0,sizeof(*matrix));matrix->_11=matrix->_22=matrix->_33=matrix->_44=1;}
HRESULT WINAPI Shader(IDirect3DDevice9 *self,IDirect3DVertexShader9 *shader)
{
    assert(self==reinterpret_cast<IDirect3DDevice9 *>(&device) && !shader);
    assert(!g_RenderBatch && renderer->mode==1);
    assert(Count(&g_ChainManager->updateHead.link)==2 && Count(&g_ChainManager->drawHead.link)==28);
    ++shaders;return E_FAIL;
}
HRESULT WINAPI Transform(IDirect3DDevice9 *,D3DTRANSFORMSTATETYPE kind,const D3DMATRIX *matrix)
{
    if(quadFamily){assert(kind==D3DTS_WORLD || kind==D3DTS_TEXTURE0);if(kind==D3DTS_WORLD)worldMatrix=*matrix;}
    else assert(kind==D3DTS_VIEW || kind==D3DTS_PROJECTION);
    ++transforms;return E_FAIL;
}
HRESULT WINAPI Viewport(IDirect3DDevice9 *,const D3DVIEWPORT9 *viewport)
{
    assert(viewport==&StageRuntime(&g_MainRuntime).activeCamera->viewport);
    assert(viewport->Width==640 && viewport->Height==480);++viewports;return E_FAIL;
}
HRESULT WINAPI State(IDirect3DDevice9 *,D3DRENDERSTATETYPE kind,DWORD value)
{
    if(kind==D3DRS_FOGENABLE)assert(value==static_cast<DWORD>(StageRuntime(&g_MainRuntime).fogEnabled));
    else if(kind==D3DRS_TEXTUREFACTOR)assert(value==static_cast<unsigned int>(renderer->mode));
    else assert((kind==D3DRS_ZWRITEENABLE && value==FALSE) || (kind==D3DRS_ZFUNC && value==D3DCMP_ALWAYS));
    return E_FAIL;
}
HRESULT WINAPI Stage(IDirect3DDevice9 *,DWORD stage,D3DTEXTURESTAGESTATETYPE,DWORD)
{assert(stage==0);return E_FAIL;}
HRESULT WINAPI Fvf(IDirect3DDevice9 *,DWORD value)
{assert(value==(worldSubmission?(D3DFVF_XYZ|D3DFVF_TEX1):(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|((drawingFamily && familyStride==20)?0:D3DFVF_TEX1))));return E_FAIL;}
HRESULT WINAPI Texture(IDirect3DDevice9 *,DWORD stage,IDirect3DBaseTexture9 *texture)
{assert(!stage && texture==reinterpret_cast<IDirect3DBaseTexture9 *>(0x1000));return E_FAIL;}
HRESULT WINAPI Sampler(IDirect3DDevice9 *,DWORD stage,D3DSAMPLERSTATETYPE,DWORD)
{assert(!stage);return E_FAIL;}
HRESULT WINAPI Draw(IDirect3DDevice9 *,D3DPRIMITIVETYPE kind,UINT count,const void *data,UINT stride)
{
    if(drawingFamily)
    {
        assert(familyCalls<2 && kind==familyKind && count==familyCount && stride==familyStride);
        assert(data==familyData+familyCalls*familyVertices*stride && familyVertices<=8);
        memcpy(familyOutput[familyCalls],data,familyVertices*stride);++familyCalls;return E_FAIL;
    }
    assert(kind==D3DPT_TRIANGLELIST && count==2 && stride==sizeof(RenderVertex));
    assert(data>=renderer->vertices && data<renderer->vertices+0x20000);
    memcpy(submitted,data,sizeof(submitted));++batches;return E_FAIL;
}
HRESULT WINAPI CreateBuffer(IDirect3DDevice9 *,UINT bytes,DWORD usage,DWORD fvf,D3DPOOL pool,IDirect3DVertexBuffer9 **out,HANDLE *shared)
{
    assert(bytes==sizeof(upload) && !usage && fvf==0x102 && pool==D3DPOOL_MANAGED && !shared);
    assert(out==&reinterpret_cast<SceneWorldQuadBufferView *>(renderer)->worldVertices && !*out);
    *out=reinterpret_cast<IDirect3DVertexBuffer9 *>(&worldBuffer);return E_FAIL;
}
HRESULT WINAPI LockBuffer(IDirect3DVertexBuffer9 *self,UINT offset,UINT bytes,void **out,DWORD flags)
{assert(self==reinterpret_cast<IDirect3DVertexBuffer9 *>(&worldBuffer) && !offset && !bytes && !flags);*out=upload;return E_FAIL;}
HRESULT WINAPI UnlockBuffer(IDirect3DVertexBuffer9 *self)
{assert(self==reinterpret_cast<IDirect3DVertexBuffer9 *>(&worldBuffer));return E_FAIL;}
ULONG WINAPI ReleaseBuffer(IDirect3DVertexBuffer9 *self)
{assert(self==reinterpret_cast<IDirect3DVertexBuffer9 *>(&worldBuffer) && renderer->unknown4b564c);++bufferReleases;return 7;}
HRESULT WINAPI Stream(IDirect3DDevice9 *,UINT index,IDirect3DVertexBuffer9 *buffer,UINT offset,UINT stride)
{assert(!index && !offset && stride==20 && buffer==reinterpret_cast<IDirect3DVertexBuffer9 *>(&worldBuffer));++streams;return E_FAIL;}
HRESULT WINAPI DrawWorld(IDirect3DDevice9 *,D3DPRIMITIVETYPE kind,UINT start,UINT count)
{
    assert(worldSubmission && kind==D3DPT_TRIANGLESTRIP && !start && count==2);
    assert(StageRuntime(&g_MainRuntime).fogEnabled==(worldDraws?1:0));++worldDraws;return E_FAIL;
}
void CheckRegistration()
{
    ChainElement *heads[]={&g_ChainManager->updateHead,&g_ChainManager->drawHead};
    for(int list=0;list<2;++list)
    {
        int priority=-1,n=0;ChainNode *previous=&heads[list]->link;
        for(ChainNode *node=previous->next;node;node=node->next)
        {
            ChainElement *element=node->element;
            assert(node->previous==previous && &element->link==node && element->context==renderer);
            assert((element->flags&3)==3 && !element->unknown0c && !element->auxiliaryCallback);
            assert(element->priority>priority);priority=element->priority;previous=node;++n;
        }
        assert(n==(list?28:2));
    }
    assert(g_ChainManager->updateHead.link.next->element->callback==SceneAnimationSecondaryUpdateCallback);
    assert(g_ChainManager->updateHead.link.next->next->element->callback==SceneAnimationPrimaryUpdateCallback);
}
void Buffers()
{
    renderer->quadCount=9;renderer->primitiveCount=11;
    ResetRenderBatchBuffers();
    assert(!renderer->quadCount && !renderer->primitiveCount);
    assert(renderer->nextVertex==renderer->vertices && renderer->batchStart==renderer->vertices);
    assert(renderer->nextPrimitive==renderer->primitiveVertices && renderer->primitiveStart==renderer->primitiveVertices);
    RenderVertex quad[4];memset(quad,0,sizeof(quad));
    for(int i=0;i<4;++i){quad[i].x=static_cast<float>(i);quad[i].color=0xff000000u+i;quad[i].rhw=1;}
    assert(AppendRenderQuad(g_RenderBatch,quad)==0 && renderer->quadCount==1);
    FlushRenderBatch(g_RenderBatch);
    const int order[]={0,1,2,1,2,3};
    for(int i=0;i<6;++i)assert(submitted[i].x==quad[order[i]].x && submitted[i].color==quad[order[i]].color);
    assert(!renderer->quadCount && renderer->batchStart==renderer->nextVertex && renderer->nextVertex==renderer->vertices+6);
    ResetRenderBatchBuffers();
}
struct Command {AnimationVmInstruction header;AnimationVmOperand args[3];};
Command script[6],terminal;
void CommandAt(int index,int opcode,int time=0,unsigned short references=0)
{
    script[index].header.opcode=static_cast<short>(opcode);script[index].header.byteSize=sizeof(Command);
    script[index].header.time=static_cast<short>(time);script[index].header.references=references;
}
SceneAnimationVmView *Find(unsigned int id)
{return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(id)));}
struct ReleaseObserver
{
    void Invoke()
    {
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(this);
        assert(releases<2 && vm->generatedVertices && renderer->used[vm-renderer->pool]);
        releasedIds[releases++]=vm->id;
    }
};
SceneVmReleaseCallback ReleaseEntry()
{
    union Entry {void(ReleaseObserver::*member)();SceneVmReleaseCallback callback;} entry;
    typedef char MemberSize[sizeof(entry)==4?1:-1];entry.member=&ReleaseObserver::Invoke;return entry.callback;
}
void ExpectFamily(D3DPRIMITIVETYPE kind,unsigned int count,unsigned int stride,unsigned int vertices,const void *data)
{
    familyKind=kind;familyCount=count;familyStride=stride;familyVertices=vertices;
    familyData=static_cast<const unsigned char *>(data);familyCalls=0;memset(familyOutput,0,sizeof(familyOutput));
}
ScenePrimitiveVertex *PrimitiveOutput(int call)
{return reinterpret_cast<ScenePrimitiveVertex *>(familyOutput[call]);}
void StreamAndPrimitiveFamilies(SceneAnimationVmView *vm)
{
    drawingFamily=true;
    SceneVmGeometryView &geometry=*reinterpret_cast<SceneVmGeometryView *>(vm);
    vm->generatedVertices=malloc(6*sizeof(RenderVertex));assert(vm->generatedVertices);
    RenderVertex *vertices=static_cast<RenderVertex *>(vm->generatedVertices);
    for(int i=0;i<6;++i)
    {memset(&vertices[i],0,sizeof(vertices[i]));vertices[i].x=static_cast<float>(i);vertices[i].rhw=1;vertices[i].color=0xff000000u+i;}
    geometry.pointCount=3;
    const int streamModes[]={9,12,13,11};
    for(int i=0;i<4;++i)
    {
        vm->flags.value=3u|(static_cast<unsigned int>(streamModes[i])<<23);
        ExpectFamily(i==3?D3DPT_TRIANGLEFAN:D3DPT_TRIANGLESTRIP,4,sizeof(RenderVertex),6,vertices);
        assert(DrawSceneAnimationVm(g_RenderBatch,vm)==0 && familyCalls==1);
        assert(!memcmp(familyOutput[0],vertices,6*sizeof(RenderVertex)));
        assert(renderer->geometry==(i==3?1:3) && renderer->textureStageMode==1);
    }
    // Fan accepts transparent primary color; strip has its own alpha gate.
    vm->color=0x00112233;
    ExpectFamily(D3DPT_TRIANGLEFAN,4,sizeof(RenderVertex),6,vertices);
    assert(DrawSceneAnimationVm(g_RenderBatch,vm)==0 && familyCalls==1);
    vm->flags.value=3u|(9u<<23);familyCalls=0;
    assert(DrawSceneAnimationVm(g_RenderBatch,vm)==-1 && !familyCalls);
    vm->color=0xff112233;
    vm->flags.value&=~1u;assert(DrawSceneAnimationVm(g_RenderBatch,vm)==-1 && !familyCalls);
    vm->flags.value|=1u;vm->flags.value&=~2u;
    assert(DrawSceneAnimationVm(g_RenderBatch,vm)==-1 && !familyCalls);
    SceneAnimationVmView parent;memset(&parent,0,sizeof(parent));
    parent.position.x=10;parent.position.y=20;parent.scaleX=2;parent.scaleY=3;
    vm->parent=&parent;vm->rotation.z=0;vm->alternateColor=0x80445566;geometry.pointCount=4;
    const int primitiveModes[]={14,18,19,20,15,16};
    for(int i=0;i<6;++i)
    {
        int mode=primitiveModes[i];bool circle=mode==15 || mode==16;
        unsigned char *begin=renderer->nextPrimitive;
        vm->flags.value=3u|(static_cast<unsigned int>(mode)<<23);
        ExpectFamily(mode==15?D3DPT_TRIANGLEFAN:(mode==16?D3DPT_LINESTRIP:D3DPT_TRIANGLESTRIP),
            circle?4:2,sizeof(ScenePrimitiveVertex),mode==15?6:(mode==16?5:4),begin);
        int calls=(mode==19 || mode==20)?2:1;
        assert(DrawSceneAnimationVm(g_RenderBatch,vm)==0 && familyCalls==calls);
        assert(renderer->nextPrimitive==begin+calls*familyVertices*sizeof(ScenePrimitiveVertex));
        ScenePrimitiveVertex *last=PrimitiveOutput(calls-1);
        assert(last[0].rhw==1 && last[0].z==0 && last[0].color==vm->color);
        assert(last[0].position.x==(mode==15?110:(mode==16?130:120)));
        assert(last[0].position.y==(circle?120:150));
        if(mode==18 || mode==20)assert(last[1].color==vm->alternateColor && last[2].color==vm->color);
        if(mode==19 || mode==20)
        {
            assert(PrimitiveOutput(0)[0].color==0x7f112233);
            assert(PrimitiveOutput(0)[0].position.x==120.5f && PrimitiveOutput(0)[0].position.y==150.5f);
        }
        if(mode==15)assert(last[1].color==vm->alternateColor && last[1].position.x==130 && last[1].position.y==120);
        assert(renderer->geometry==1 && renderer->textureStageMode==0);
    }
    // Primitive dispatch does not inherit the textured families' alpha gate.
    vm->color=0x00112233;vm->flags.value=3u|(14u<<23);
    ExpectFamily(D3DPT_TRIANGLESTRIP,2,sizeof(ScenePrimitiveVertex),4,renderer->nextPrimitive);
    assert(DrawSceneAnimationVm(g_RenderBatch,vm)==0 && familyCalls==1 && PrimitiveOutput(0)[0].color==0x00112233);
    const int defaults[]={10,21,31};
    for(int i=0;i<3;++i)
    {vm->flags.value=3u|(static_cast<unsigned int>(defaults[i])<<23);familyCalls=0;assert(DrawSceneAnimationVm(g_RenderBatch,vm)==0 && !familyCalls);}
    ScenePrimitivePoint points[2]={{1,2},{3,4}};unsigned int colors[2]={0x12345678,0xabcdef01};
    unsigned char *begin=renderer->nextPrimitive;
    ExpectFamily(D3DPT_LINESTRIP,1,sizeof(ScenePrimitiveVertex),2,begin);
    assert(DrawScenePolyline(points,colors,2)==0 && familyCalls==1 && renderer->nextPrimitive==begin+40);
    assert(PrimitiveOutput(0)[0].position.x==1 && PrimitiveOutput(0)[1].position.y==4 && PrimitiveOutput(0)[1].color==colors[1]);
    begin=renderer->nextPrimitive;
    renderer->nextPrimitive=reinterpret_cast<unsigned char *>(&renderer->nextPrimitive)-3*sizeof(ScenePrimitiveVertex);
    familyCalls=0;assert(DrawScenePolyline(points,colors,2)==0 && !familyCalls);
    renderer->nextPrimitive=begin;
    ExpectFamily(D3DPT_LINESTRIP,0xffffffffu,sizeof(ScenePrimitiveVertex),0,begin);
    assert(DrawScenePolyline(0,0,0)==0 && familyCalls==1 && renderer->nextPrimitive==begin);
    vm->parent=0;vm->color=0xff112233;free(vm->generatedVertices);vm->generatedVertices=0;
    drawingFamily=false;
}
void QuadAndWorldFamilies(SceneAnimationVmView *vm)
{
    quadFamily=true;worldSubmission=false;projects=vectorTransforms=rotations=multiplies=worldDraws=streams=bufferReleases=0;
    ResetRenderBatchBuffers();
    for(int i=0;i<4;++i)g_WorldQuadTemplate[i].unknown00c=0x12345678;
    InitializeSceneRendererWorldBuffer();
    SceneWorldQuadBufferView &buffer=*reinterpret_cast<SceneWorldQuadBufferView *>(renderer);
    assert(streams==1 && !memcmp(upload,buffer.quad,sizeof(upload)));
    assert(upload[0].position.x==-128 && upload[3].position.y==128 && upload[3].u==1 && upload[3].v==1);
    for(int i=0;i<4;++i)assert(g_WorldQuadTemplate[i].unknown00c==0x12345678 && g_AnimationTemplateQuad[i].rhw==1);
    StageRuntimeView &runtime=StageRuntime(&g_MainRuntime);
    StageCameraVectorsView &vectors=*reinterpret_cast<StageCameraVectorsView *>(runtime.activeCamera);
    vectors.right.x=1;vectors.right.y=vectors.right.z=0;
    for(int i=0;i<3;++i){runtime.cameras[i].fogStart=1000;runtime.cameras[i].fogEnd=2000;}
    Identity(&vm->transform);Identity(&vm->savedTransform);Identity(&vm->textureTransform);
    vm->scale050=vm->scale054=1;vm->rotation.x=vm->rotation.y=vm->rotation.z=0;
    const int modes[]={0,1,2,3,4,5,6,7,8,17};
    for(int n=0;n<10;++n)
    {
        int mode=modes[n];vm->flags.value=3u|(static_cast<unsigned int>(mode)<<23);
        worldSubmission=mode==8 || mode==17;batches=0;
        if(mode==5)
        {
            vm->flags.value|=12;vm->rotation.x=1;vm->rotation.y=2;vm->rotation.z=0.25f;
            for(int i=0;i<4;++i){g_AnimationQuad[i].x=80+(i&1)*10.0f;g_AnimationQuad[i].y=90+(i>>1)*20.0f;g_AnimationQuad[i].rhw=2.0f+i;}
        }
        assert(DrawSceneAnimationVm(g_RenderBatch,vm)==0);
        if(worldSubmission)
        {assert(!renderer->quadCount && !batches && worldMatrix._41==100 && worldMatrix._42==100);}
        else
        {
            assert(renderer->quadCount==1);FlushRenderBatch(g_RenderBatch);assert(batches==1);
            if(mode==0)assert(submitted[0].x==94.5f && submitted[0].y==89.5f);
            if(mode==2 || mode==4 || mode==6)assert(submitted[0].x==95 && submitted[0].y==90);
            if(mode==5)
            {
                assert(submitted[0].x==80 && submitted[0].y==90 && submitted[0].rhw==2 && !(vm->flags.value&12));
                assert(rotations==3 && multiplies==3 && renderer->world._41==100 && renderer->world._42==100);
                for(int i=0;i<4;++i)assert(g_AnimationQuad[i].rhw==1);
                vm->rotation.x=vm->rotation.y=vm->rotation.z=0;
            }
            assert(submitted[0].color==vm->color);
        }
    }
    assert(projects==4 && vectorTransforms==4 && worldDraws==2 && streams==2 && !runtime.fogEnabled);
    worldSubmission=false;
    // Real fog conversion with controlled SDK coordinates: distance exactly 100.
    vectors.position.x=100;vectors.position.y=vectors.position.z=0;
    runtime.cameras[0].fogStart=0;runtime.cameras[0].fogEnd=200;
    runtime.cameras[1].fogStart=0;runtime.cameras[1].fogEnd=200;runtime.cameras[1].fogColor=0xdeadbeef;
    vm->flags.value=3u|(6u<<23);batches=0;
    assert(DrawSceneAnimationVm(g_RenderBatch,vm)==0);FlushRenderBatch(g_RenderBatch);
    assert(batches==1 && submitted[0].color==0x7f09111a);
    reinterpret_cast<StageCameraVectorsView *>(&runtime.cameras[0].view)->position=vectors.position;
    vm->flags.value=3u|(7u<<23);batches=0;
    assert(DrawSceneAnimationVm(g_RenderBatch,vm)==0);FlushRenderBatch(g_RenderBatch);
    assert(batches==1 && submitted[0].color!=vm->color && submitted[2].color==0xffadbeef);
    runtime.cameras[1].fogEnd=75;vm->flags.value=3u|(6u<<23);batches=0;
    assert(DrawSceneAnimationVm(g_RenderBatch,vm)==-1 && !renderer->quadCount && !batches);
    projectionDepth=2;vm->flags.value=3u|(4u<<23);
    int before=projects;assert(DrawSceneAnimationVm(g_RenderBatch,vm)==-1 && projects==before+1 && !renderer->quadCount);
    projectionDepth=0.5f;
    ReleaseSceneRendererWorldBuffer();assert(bufferReleases==1 && !buffer.worldVertices);
    ReleaseSceneRendererWorldBuffer();assert(bufferReleases==1);
    quadFamily=false;
}
void ExecutionAndDrawing()
{
    SceneAnimationFileView file;memset(&file,0,sizeof(file));
    AnimationChunkHeaderView data={0};AnimationSpriteView sprite;memset(&sprite,0,sizeof(sprite));
    AnimationDocumentTextureView texture={0};texture.texture=reinterpret_cast<IDirect3DTexture9 *>(0x1000);
    sprite.texture=&texture;sprite.width=10;sprite.height=20;sprite.textureWidth=sprite.textureHeight=128;
    sprite.scaleX=sprite.scaleY=1;sprite.u0=0.25f;sprite.v0=0.5f;sprite.u1=0.75f;sprite.v1=1;
    unsigned char *scripts[]={reinterpret_cast<unsigned char *>(script),reinterpret_cast<unsigned char *>(&terminal)};
    file.data=&data;file.scripts=scripts;file.sprites=&sprite;file.index=7;
    unsigned int first=CreateSceneAnimationVmId(&file,0,0,0,0).value;
    unsigned int dead=CreateSceneAnimationVmId(&file,1,0,0,0).value;
    unsigned int second=CreateSceneAnimationVmId(&file,0,31,0,4).value;
    SceneAnimationVmView *a=Find(first),*b=Find(second);assert(a && b && Find(dead));
    assert(renderer->poolCursor==3 && renderer->used[0] && renderer->used[1] && renderer->used[2]);
    assert(reinterpret_cast<SceneVmRegistryView *>(renderer)->executedScripts==3);
    assert(g_ChainManager->ExecuteUpdateChain()==2 && !Find(dead) && !renderer->used[1]);
    assert(reinterpret_cast<AnimationVmExecutionView *>(a)->integers[0]==42 && a->time.current==2);
    assert(a->nextInDrawLayer==0 && renderer->layers[0].nextInDrawLayer==a && renderer->layers[31].nextInDrawLayer==b);
    assert(reinterpret_cast<SceneVmRegistryView *>(renderer)->processedVms==3);
    StageRuntime(&g_MainRuntime).activeCamera=&StageRuntime(&g_MainRuntime).cameras[1].view;
    StageRuntime(&g_MainRuntime).activeCameraIndex=1;StageRuntime(&g_MainRuntime).fogEnabled=3;
    batches=looks=perspectives=viewports=transforms=0;
    assert(ExecuteDrawChain()==28);
    assert(batches==2 && looks==5 && perspectives==5 && viewports==5 && transforms==10);
    assert(!renderer->quadCount && renderer->batchStart==renderer->nextVertex);
    assert(renderer->nextVertex==renderer->vertices+12 && renderer->textureStageMode==1);
    assert(submitted[0].x==95 && submitted[0].y==90 && submitted[0].color==0xff112233);
    assert(submitted[5].x==105 && submitted[5].y==110);
    assert(!StageRuntime(&g_MainRuntime).fogEnabled && StageRuntime(&g_MainRuntime).activeCameraIndex==1);
    assert(!g_MainRuntime.criticalDepth[0] && !g_MainRuntime.criticalDepth[9]);
    StreamAndPrimitiveFamilies(a);
    QuadAndWorldFamilies(a);
    a->generatedVertices=malloc(32);b->generatedVertices=malloc(32);
    renderer->pool[4095].generatedVertices=malloc(32);renderer->standalone.generatedVertices=malloc(32);
    renderer->layers[31].generatedVertices=malloc(32);
    assert(a->generatedVertices && b->generatedVertices && renderer->pool[4095].generatedVertices && renderer->standalone.generatedVertices && renderer->layers[31].generatedVertices);
    a->releaseCallback=b->releaseCallback=ReleaseEntry();releases=0;
    renderer->~SceneRendererView();
    assert(releases==2 && releasedIds[0]==first && releasedIds[1]==second);
    const size_t offsets[]={offsetof(SceneRendererView,pool)+offsetof(SceneAnimationVmView,generatedVertices),
        offsetof(SceneRendererView,pool)+4095*sizeof(SceneAnimationVmView)+offsetof(SceneAnimationVmView,generatedVertices),
        offsetof(SceneRendererView,standalone)+offsetof(SceneAnimationVmView,generatedVertices),
        offsetof(SceneRendererView,layers)+31*sizeof(SceneAnimationVmView)+offsetof(SceneAnimationVmView,generatedVertices)};
    for(int i=0;i<4;++i){void *value;memcpy(&value,reinterpret_cast<unsigned char *>(renderer)+offsets[i],sizeof(value));assert(!value);}
    // Registration and the global pointer survive the destructor in the target.
    assert(g_RenderBatch==reinterpret_cast<RenderBatchView *>(renderer));
    assert(Count(&g_ChainManager->updateHead.link)==2 && Count(&g_ChainManager->drawHead.link)==28);
}
void Example(bool locking)
{
    ChainManagerView manager;memset(&manager,0,sizeof(manager));
    manager.updateHead.link.element=&manager.updateHead;manager.drawHead.link.element=&manager.drawHead;g_ChainManager=&manager;
    g_MainRuntime.flags=locking?0x8000:0;g_RenderBatch=0;
    for(int i=0;i<3;++i)
    {
        CameraView &camera=StageRuntime(&g_MainRuntime).cameras[i].view;
        camera.viewport.Width=640;camera.viewport.Height=480;camera.viewport.MaxZ=1;
        camera.offsetX=camera.offsetY=0;
    }
    void *storage=malloc(sizeof(SceneRendererView));assert(storage);renderer=static_cast<SceneRendererView *>(storage);
    int previous=shaders;assert(new(storage) SceneRendererView==renderer && shaders==previous+1);
    CheckRegistration();
    assert(renderer->pool[4095].flags.value==7 && !renderer->standalone.flags.value && !renderer->layers[31].flags.value);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    Buffers();ExecutionAndDrawing();
    while(manager.updateHead.link.next)UnregisterChainElement(&manager,manager.updateHead.link.next->element);
    while(manager.drawHead.link.next)UnregisterChainElement(&manager,manager.drawHead.link.next->element);
    free(storage);renderer=0;g_RenderBatch=0;g_ChainManager=0;
}
}

// SDK numerics are controlled input boundaries; all owned camera/drawing code runs.
extern "C" D3DMATRIX *WINAPI D3DXMatrixLookAtLH(D3DMATRIX *out,const CameraVector *eye,const CameraVector *at,const CameraVector *up)
{assert(eye->x==320 && eye->y==240 && eye->z>1000 && !at->z && up->y==-1);Identity(out);++looks;return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixPerspectiveFovLH(D3DMATRIX *out,float fov,float aspect,float nearPlane,float farPlane)
{assert(fov>0.3f && aspect>1.3f && nearPlane==1 && farPlane==10000);Identity(out);++perspectives;return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *out,float angle)
{assert(quadFamily && rotations==0 && angle==1);Identity(out);++rotations;return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *out,float angle)
{assert(quadFamily && rotations==1 && angle==2);Identity(out);++rotations;return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *out,float angle)
{assert(quadFamily && rotations==2 && angle==0.25f);Identity(out);++rotations;return out;}
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *out,const D3DMATRIX *left,const D3DMATRIX *right)
{assert(quadFamily && out==left && right!=left);*out=*left;++multiplies;return out;}
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *out,const CameraVector *in,const D3DVIEWPORT9 *viewport,const D3DMATRIX *projection,const D3DMATRIX *view,const D3DMATRIX *world)
{
    CameraView *camera=StageRuntime(&g_MainRuntime).activeCamera;
    assert(quadFamily && viewport==&camera->viewport && projection==&camera->projection && view==&camera->view);
    assert(world->_41==100 && world->_42==100 && world->_43==0);
    out->x=100+in->x*2;out->y=100+in->y*2;out->z=projectionDepth;++projects;return out;
}
extern "C" FogTransformVector *WINAPI D3DXVec3Transform(FogTransformVector *out,const CameraVector *in,const D3DMATRIX *matrix)
{
    assert(quadFamily && matrix==&renderer->world);
    out->x=in->x+matrix->_41;out->y=in->y+matrix->_42;out->z=in->z+matrix->_43;out->w=1;++vectorTransforms;return out;
}
int main()
{
    memset(script,0,sizeof(script));memset(&terminal,0,sizeof(terminal));
    CommandAt(0,3);CommandAt(1,48);script[1].args[0].real=100;script[1].args[1].real=100;
    CommandAt(2,67);script[2].args[0].integer=2;
    CommandAt(3,52);script[3].args[0].integer=0x11;script[3].args[1].integer=0x22;script[3].args[2].integer=0x33;
    CommandAt(4,6,0,1);script[4].args[0].integer=10000;script[4].args[1].integer=42;
    CommandAt(5,0,100);terminal.header.opcode=2;terminal.header.byteSize=sizeof(Command);
    device.methods=methods;methods[92]=reinterpret_cast<void *>(Shader);methods[44]=reinterpret_cast<void *>(Transform);
    methods[47]=reinterpret_cast<void *>(Viewport);methods[57]=reinterpret_cast<void *>(State);
    methods[67]=reinterpret_cast<void *>(Stage);methods[89]=reinterpret_cast<void *>(Fvf);
    methods[65]=reinterpret_cast<void *>(Texture);methods[69]=reinterpret_cast<void *>(Sampler);methods[83]=reinterpret_cast<void *>(Draw);
    methods[26]=reinterpret_cast<void *>(CreateBuffer);methods[100]=reinterpret_cast<void *>(Stream);methods[81]=reinterpret_cast<void *>(DrawWorld);
    worldBuffer.methods=bufferMethods;bufferMethods[2]=reinterpret_cast<void *>(ReleaseBuffer);
    bufferMethods[11]=reinterpret_cast<void *>(LockBuffer);bufferMethods[12]=reinterpret_cast<void *>(UnlockBuffer);
    g_MainRuntime.d3dDevice=&device;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    Example(false);Example(true);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);return 0;
}
