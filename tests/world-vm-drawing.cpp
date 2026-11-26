#include "SceneAnimationWorld.hpp"
#include "SceneRendererWorldBuffer.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

struct WorldTestRuntime {MainRuntimeView runtime;unsigned char tail[sizeof(StageRuntimeView)-sizeof(MainRuntimeView)];};
WorldTestRuntime g_WorldTestRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_WorldTestRuntime@@3UWorldTestRuntime@@A")
RenderBatchView *g_RenderBatch;RenderVertex g_AnimationQuad[4];
SceneWorldQuadTemplateVertex g_WorldQuadTemplate[4];
namespace
{
RenderBatchView *a,*b;SceneAnimationVmView *vm;
AnimationSpriteView sprite;AnimationDocumentTextureView texture;
void *methods[119];struct Device {void **methods;} device,replacementDevice;
void *bufferMethods[14];struct Buffer {void **methods;int id;} buffers[4];
struct Upload {unsigned int prefix[2];SceneWorldQuadVertex quad[4];unsigned int suffix[2];} upload;
bool bufferMutation,bufferFailure;int oldReleases;
struct Event {char kind;const void *receiver;unsigned int key,value;};Event events[128];int count;
D3DMATRIX submittedWorld,submittedTexture;int worldCalls,textureCalls,rotationCalls,multiplyCalls,buildCalls,submitCalls,billboardResult,projectedResult;
int flushAction;bool mutateZ,flipGlobal,expectFog;unsigned char submitFlags;float lastRhw;
D3DMATRIX *rotationOutput;int rotationAxis;
SceneWorldRendererView &World(){return *reinterpret_cast<SceneWorldRendererView *>(a);}
AnimationDrawRendererView &State(){return *reinterpret_cast<AnimationDrawRendererView *>(a);}
AnimationDrawVmView &Drawing(){return *reinterpret_cast<AnimationDrawVmView *>(vm);}
void Log(char kind,const void *r=0,unsigned int key=0,unsigned int value=0)
{assert(count<128);events[count].kind=kind;events[count].receiver=r;events[count].key=key;events[count++].value=value;}
void Identity(D3DMATRIX &m){memset(&m,0,sizeof(m));m._11=m._22=m._33=m._44=1;}
void Near(float value,float expected){assert(fabs(value-expected)<0.0001f);}
void Reset()
{
    memset(a,0,sizeof(AnimationDrawRendererView));memset(b,0,sizeof(AnimationDrawRendererView));memset(vm,0,sizeof(*vm));
    memset(&g_WorldTestRuntime,0,sizeof(g_WorldTestRuntime));memset(&sprite,0,sizeof(sprite));memset(&texture,0,sizeof(texture));
    g_MainRuntime.d3dDevice=&device;g_RenderBatch=b;texture.texture=reinterpret_cast<IDirect3DTexture9 *>(0x1234);sprite.texture=&texture;
    vm->sprite=&sprite;vm->flags.value=3;vm->color=0xff112233;vm->scaleX=vm->scaleY=vm->scale050=vm->scale054=1;
    Identity(vm->transform);Identity(vm->savedTransform);Identity(vm->textureTransform);
    World().textureFactor=vm->color;World().worldVertices=reinterpret_cast<IDirect3DVertexBuffer9 *>(0x5678);
    count=worldCalls=textureCalls=rotationCalls=multiplyCalls=buildCalls=submitCalls=flushAction=0;
    mutateZ=flipGlobal=expectFog=false;billboardResult=projectedResult=0;
    bufferMutation=bufferFailure=false;oldReleases=0;
}
HRESULT WINAPI SetState(IDirect3DDevice9 *,D3DRENDERSTATETYPE key,DWORD value)
{
    Log('S',0,key,value);
    if(key==D3DRS_TEXTUREFACTOR && mutateZ){vm->position.z=9;vm->offset.z=90;vm->extraOffset.z=900;vm->position.x=888;}
    return S_OK;
}
HRESULT WINAPI Sampler(IDirect3DDevice9 *,DWORD stage,D3DSAMPLERSTATETYPE key,DWORD value)
{assert(!stage);Log('L',0,key,value);return S_OK;}
HRESULT WINAPI Transform(IDirect3DDevice9 *,D3DTRANSFORMSTATETYPE kind,const D3DMATRIX *matrix)
{
    if(kind==D3DTS_WORLD){submittedWorld=*matrix;++worldCalls;Log('W');if(expectFog)assert(StageRuntime(&g_MainRuntime).fogEnabled==1);}
    else{assert(kind==D3DTS_TEXTURE0);submittedTexture=*matrix;++textureCalls;Log('U');}
    return S_OK;
}
HRESULT WINAPI Texture(IDirect3DDevice9 *,DWORD stage,IDirect3DBaseTexture9 *value)
{assert(!stage && value==texture.texture);Log('T');return S_OK;}
HRESULT WINAPI Stream(IDirect3DDevice9 *self,UINT stream,IDirect3DVertexBuffer9 *buffer,UINT offset,UINT stride)
{assert(!stream && !offset && stride==20 && buffer==World().worldVertices);Log('B',self);return bufferFailure?E_FAIL:S_OK;}
SceneWorldQuadBufferView &QuadBuffer(){return *reinterpret_cast<SceneWorldQuadBufferView *>(a);}
HRESULT WINAPI CreateBuffer(IDirect3DDevice9 *self,UINT bytes,DWORD usage,DWORD fvf,D3DPOOL pool,
    IDirect3DVertexBuffer9 **output,HANDLE *shared)
{
    assert(self==reinterpret_cast<IDirect3DDevice9 *>(&device) && bytes==80 && !usage && fvf==0x102);
    assert(pool==D3DPOOL_MANAGED && !shared && output==&QuadBuffer().worldVertices);
    assert(*output==reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers));
    Log('C',self);*output=reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+1);
    if(bufferMutation)
    {
        g_RenderBatch=b;g_MainRuntime.d3dDevice=&replacementDevice;
        QuadBuffer().quad[0].position.x=900;QuadBuffer().quad[2].u=0.25f;
    }
    return bufferFailure?E_FAIL:S_OK;
}
HRESULT WINAPI LockBuffer(IDirect3DVertexBuffer9 *self,UINT offset,UINT bytes,void **data,DWORD flags)
{
    assert(self==reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+1) && !offset && !bytes && !flags);
    Log('K',self);*data=upload.quad;
    if(bufferMutation)
    {
        QuadBuffer().worldVertices=reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+2);
        QuadBuffer().quad[1].v=0.75f;
    }
    return bufferFailure?E_FAIL:S_OK;
}
HRESULT WINAPI UnlockBuffer(IDirect3DVertexBuffer9 *self)
{
    assert(self==reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+(bufferMutation?2:1)));
    Log('Q',self);assert(memcmp(upload.quad,QuadBuffer().quad,sizeof(upload.quad))==0);
    if(bufferMutation)QuadBuffer().worldVertices=reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+3);
    return bufferFailure?E_FAIL:S_OK;
}
ULONG WINAPI ReleaseBuffer(IDirect3DVertexBuffer9 *self)
{
    assert(self==reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+(bufferMutation?3:1)));
    Log('R',self);++oldReleases;
    if(bufferMutation)
    {
        g_RenderBatch=b;QuadBuffer().worldVertices=reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+2);
        reinterpret_cast<SceneWorldQuadBufferView *>(b)->worldVertices=reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+1);
    }
    return 42; // The release owner ignores the reference-count result.
}
HRESULT WINAPI Fvf(IDirect3DDevice9 *,DWORD value){assert(value==0x102);Log('V');return S_OK;}
HRESULT WINAPI Stage(IDirect3DDevice9 *,DWORD stage,D3DTEXTURESTAGESTATETYPE key,DWORD value)
{assert(!stage);Log('G',0,key,value);if(flipGlobal && key==D3DTSS_ALPHAOP)g_RenderBatch=a;return S_OK;}
HRESULT WINAPI Draw(IDirect3DDevice9 *,D3DPRIMITIVETYPE kind,UINT start,UINT primitives)
{assert(kind==D3DPT_TRIANGLESTRIP && !start && primitives==2);Log('D');return S_OK;}
D3DMATRIX *Rotation(D3DMATRIX *out,float angle,int axis)
{
    assert(!(vm->flags.value&8) && (vm->flags.value&4));assert(angle==static_cast<float>(axis));
    ++rotationCalls;rotationAxis=axis;rotationOutput=out;Identity(*out);out->_44=static_cast<float>(axis);Log('R',0,axis);return out;
}
void StateExamples()
{
    const int sources[]={5,5,5,2,10,9,4},destinations[]={6,2,2,1,6,1,6};
    for(int mode=0;mode<8;++mode)
    {
        Reset();State().blend=0xff;vm->flags.value|=mode<<5;a->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));
        assert(events[0].kind=='F' && events[0].receiver==a && State().blend==mode && State().applications==1);
        if(mode<7){assert(count==4 && events[1].key==D3DRS_SRCBLEND && events[1].value==sources[mode]);assert(events[2].key==D3DRS_DESTBLEND && events[2].value==destinations[mode]);assert(events[3].key==D3DRS_BLENDOP && events[3].value==(mode==2?3:1));}
        else assert(count==1);
        count=0;a->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));assert(!count && State().applications==2);
    }
    Reset();vm->flags.value|=0x10000;vm->alternateColor=0x80402010;State().tint.value=0xff80ff00;State().tintEnabled=1;
    a->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));assert(World().textureFactor==0xff403f00 && events[1].key==D3DRS_TEXTUREFACTOR);
    Reset();State().blend=0xff;flushAction=1;a->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));assert(State().blend==2 && events[3].value==D3DBLENDOP_REVSUBTRACT);
    Reset();vm->flags2=2;flushAction=2;a->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));assert(State().pointFilter==0 && events[1].kind=='L' && events[1].value==D3DTEXF_LINEAR);
    Reset();World().textureFactor=0;flushAction=3;a->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));assert(World().textureFactor==0xff112233 && vm->color==0);
}
void MatrixExamples()
{
    Reset();vm->flags.value|=12;vm->scaleX=2;vm->scaleY=3;vm->transform._11=2;vm->transform._22=3;
    vm->rotation.x=1;vm->rotation.y=2;vm->rotation.z=3;a->quadCount=1;
    assert(DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm))==0 && rotationCalls==3 && multiplyCalls==3 && !(vm->flags.value&12));
    assert(events[0].kind=='F' && vm->savedTransform._11==4 && vm->savedTransform._22==9 && vm->savedTransform._12==6);
    assert(submittedWorld._12==6 && State().geometry==2 && b->textureStageMode==1 && a->textureStageMode==0);
    Reset();vm->flags.value|=0x800c;vm->savedTransform._11=7;vm->rotation.x=1;
    DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm));assert(!rotationCalls && (vm->flags.value&12)==12 && submittedWorld._11==7);
    for(int mode=0;mode<4;++mode)
    {
        Reset();vm->flags.value|=(mode<<19)|(mode<<21);vm->savedTransform._41=9;vm->savedTransform._42=8;
        vm->position.x=1;vm->offset.x=10;vm->extraOffset.x=100;vm->position.y=2;vm->offset.y=20;vm->extraOffset.y=200;
        vm->position.z=3;vm->offset.z=30;vm->extraOffset.z=300;vm->width=10;vm->height=20;vm->scaleX=-2;vm->scaleY=-3;
        DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm));
        const float xs[]={111,101,121,9},ys[]={222,192,252,8};assert(submittedWorld._41==xs[mode] && submittedWorld._42==ys[mode] && submittedWorld._43==333);
    }
    Reset();vm->position.x=1;vm->offset.x=10;vm->extraOffset.x=100;World().textureFactor=0;mutateZ=true;
    DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm));assert(submittedWorld._41==111 && submittedWorld._43==999);
    Reset();vm->color=0;vm->alternateColor=0xffffffff;vm->flags.value|=0x10000;
    assert(DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm))==-1 && !count);
}
void TextureExamples()
{
    Reset();World().sprite=&sprite;World().texture=&texture;World().geometry=2;b->textureStageMode=1;Drawing().offsetV=0.25f;
    DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm));assert(worldCalls==1 && textureCalls==0 && count==2);
    Drawing().offsetU=0.5f;Drawing().corners[0].u=0.2f;Drawing().corners[0].v=0.3f;
    DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm));assert(textureCalls==1);Near(submittedTexture._31,0.7f);Near(submittedTexture._32,0.55f);
    Drawing().offsetU=0;vm->scale050=0.5f;vm->scale054=0.25f;vm->textureTransform._11=2;vm->textureTransform._22=3;
    DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm));assert(textureCalls==2 && submittedTexture._11==1 && submittedTexture._22==0.75f);
    Reset();flipGlobal=true;DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm));assert(g_RenderBatch==a && a->textureStageMode==1 && !b->textureStageMode);
    Reset();vm->flags.value=(17u<<23)|3;expectFog=true;assert(DrawSceneAnimationVm(a,vm)==0 && worldCalls==1 && !StageRuntime(&g_MainRuntime).fogEnabled);
}
void Wrappers()
{
    Reset();vm->rotation.z=0;
    assert(DrawAdaptiveAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm))==77 && buildCalls==1 && submitCalls==1 && !submitFlags);
    vm->rotation.z=2;assert(DrawAdaptiveUnroundedAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm))==77 && buildCalls==2 && submitCalls==2 && !submitFlags);
    billboardResult=1;assert(DrawBillboardAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm))==-1 && submitCalls==2);
    billboardResult=0;assert(DrawBillboardAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm))==77 && submitCalls==3);
    projectedResult=9;assert(DrawProjectedAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm))==77 && submitCalls==4 && lastRhw==0.25f);
    for(int i=0;i<4;++i)assert(g_AnimationQuad[i].rhw==1 && g_AnimationQuad[i].color==static_cast<unsigned int>(10+i));
}
void WorldBufferExamples(bool mutate)
{
    Reset();g_RenderBatch=a;bufferMutation=bufferFailure=mutate;
    World().worldVertices=reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers);
    memset(&upload,0xa5,sizeof(upload));memset(g_WorldQuadTemplate,0xa5,sizeof(g_WorldQuadTemplate));
    InitializeSceneRendererWorldBuffer();
    assert(count==4 && events[0].kind=='C' && events[1].kind=='K' && events[2].kind=='Q' && events[3].kind=='B');
    assert(!oldReleases && events[3].receiver==(mutate?&replacementDevice:&device));
    assert(World().worldVertices==reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+(mutate?3:1)));
    for(int i=0;i<4;++i)
    {
        float x=(i&1)?128.0f:-128.0f,y=(i&2)?128.0f:-128.0f;
        const SceneWorldQuadTemplateVertex &t=g_WorldQuadTemplate[i];
        assert(t.position.x==x && t.position.y==y && t.position.z==0 && t.u==static_cast<float>(i&1) && t.v==static_cast<float>(i>>1));
        assert(t.unknown00c==0xa5a5a5a5u);
    }
    assert(upload.prefix[0]==0xa5a5a5a5u && upload.prefix[1]==0xa5a5a5a5u);
    assert(upload.suffix[0]==0xa5a5a5a5u && upload.suffix[1]==0xa5a5a5a5u);
    if(mutate)
    {
        assert(g_RenderBatch==b && upload.quad[0].position.x==900 && upload.quad[2].u==0.25f && upload.quad[1].v==0.75f);
        assert(g_WorldQuadTemplate[0].position.x==-128 && g_WorldQuadTemplate[2].u==0 && g_WorldQuadTemplate[1].v==0);
    }
    else
    {
        // The maintained world-drawing owner consumes the newly uploaded buffer.
        count=0;assert(DrawWorldAnimationVm(a,reinterpret_cast<AnimationVmView *>(vm))==0 && State().geometry==2);
        int stream=-1,draw=-1;for(int i=0;i<count;++i){if(events[i].kind=='B')stream=i;if(events[i].kind=='D')draw=i;}
        assert(stream>=0 && draw>stream);
    }
    g_RenderBatch=a;count=0;ReleaseSceneRendererWorldBuffer();
    assert(count==1 && events[0].kind=='R' && oldReleases==1 && !World().worldVertices);
    if(mutate)
    {
        assert(g_RenderBatch==b);
        assert(reinterpret_cast<SceneWorldQuadBufferView *>(b)->worldVertices==reinterpret_cast<IDirect3DVertexBuffer9 *>(buffers+1));
    }
    else assert(g_RenderBatch==a);
    g_RenderBatch=a;ReleaseSceneRendererWorldBuffer();assert(count==1 && oldReleases==1);
}
}
// Explicit batch/D3D/D3DX and geometry/submission services. Matrix fixtures use
// axis markers to verify the call protocol, not the original D3DX numerics.
void __stdcall FlushRenderBatch(RenderBatchView *renderer)
{
    Log('F',renderer);renderer->quadCount=0;
    if(flushAction==1)vm->flags.value=(vm->flags.value&~0xe0u)|(2<<5);
    if(flushAction==2)vm->flags2=0;
    if(flushAction==3)vm->color=0;
    flushAction=0;
}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *out,float angle){return Rotation(out,angle,1);}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *out,float angle){return Rotation(out,angle,2);}
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *out,float angle){return Rotation(out,angle,3);}
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *out,const D3DMATRIX *left,const D3DMATRIX *right)
{assert(out==&vm->savedTransform && left==out && right==rotationOutput);++multiplyCalls;out->_12+=static_cast<float>(rotationAxis);Log('M');return out;}
void __stdcall BuildRotatedAnimationVmQuad(AnimationVmView *input,CameraVector *p0,CameraVector *p1,CameraVector *p2,CameraVector *p3)
{assert(input==reinterpret_cast<AnimationVmView *>(vm) && p0==reinterpret_cast<CameraVector *>(g_AnimationQuad) && p1==reinterpret_cast<CameraVector *>(g_AnimationQuad+1) && p2==reinterpret_cast<CameraVector *>(g_AnimationQuad+2) && p3==reinterpret_cast<CameraVector *>(g_AnimationQuad+3));++buildCalls;}
int __stdcall BuildBillboardAnimationVmQuad(AnimationVmView *input){assert(input==reinterpret_cast<AnimationVmView *>(vm));return billboardResult;}
int __stdcall PrepareProjectedAnimationVmTransform(RenderBatchView *renderer,AnimationVmView *input)
{assert(renderer==a && input==reinterpret_cast<AnimationVmView *>(vm));for(int i=0;i<4;++i){g_AnimationQuad[i].rhw=0.25f;g_AnimationQuad[i].color=10+i;}return projectedResult;}
int AnimationVmDrawRendererView::DrawAnimationVm(AnimationVmView *input,unsigned char flags)
{assert(this==a && input==reinterpret_cast<AnimationVmView *>(vm));++submitCalls;submitFlags=flags;lastRhw=g_AnimationQuad[0].rhw;return 77;}
#define BASIC(name) int __stdcall name(RenderBatchView *,AnimationVmView *){return 0;}
BASIC(DrawUnrotatedAnimationVm) BASIC(DrawUnroundedAnimationVm) BASIC(DrawFoggedBillboardAnimationVm) BASIC(DrawFoggedProjectedAnimationVm)
int __stdcall DrawScenePrimitive14(RenderBatchView *,unsigned int,float,float,float,float,float){return 0;}
int __stdcall DrawScenePrimitive18(RenderBatchView *,unsigned int,unsigned int,float,float,float,float,float){return 0;}
int __stdcall DrawScenePrimitive19(RenderBatchView *,unsigned int,float,float,float,float,float){return 0;}
int __stdcall DrawScenePrimitive20(RenderBatchView *,unsigned int,unsigned int,float,float,float,float,float){return 0;}
int __stdcall DrawScenePrimitive15(RenderBatchView *,unsigned int,float,float,float,float,int,unsigned int){return 0;}
int __stdcall DrawScenePrimitive16(RenderBatchView *,float,float,float,float,int,unsigned int){return 0;}
int main()
{
    a=static_cast<RenderBatchView *>(calloc(1,sizeof(AnimationDrawRendererView)));b=static_cast<RenderBatchView *>(calloc(1,sizeof(AnimationDrawRendererView)));vm=static_cast<SceneAnimationVmView *>(calloc(1,sizeof(*vm)));assert(a && b && vm);
    device.methods=replacementDevice.methods=methods;methods[57]=reinterpret_cast<void *>(SetState);methods[69]=reinterpret_cast<void *>(Sampler);methods[44]=reinterpret_cast<void *>(Transform);methods[65]=reinterpret_cast<void *>(Texture);
    methods[100]=reinterpret_cast<void *>(Stream);methods[89]=reinterpret_cast<void *>(Fvf);methods[67]=reinterpret_cast<void *>(Stage);methods[81]=reinterpret_cast<void *>(Draw);
    methods[26]=reinterpret_cast<void *>(CreateBuffer);bufferMethods[2]=reinterpret_cast<void *>(ReleaseBuffer);
    bufferMethods[11]=reinterpret_cast<void *>(LockBuffer);bufferMethods[12]=reinterpret_cast<void *>(UnlockBuffer);
    for(int i=0;i<4;++i){buffers[i].methods=bufferMethods;buffers[i].id=i;}
    StateExamples();MatrixExamples();TextureExamples();Wrappers();WorldBufferExamples(false);WorldBufferExamples(true);free(vm);free(a);free(b);return 0;
}
