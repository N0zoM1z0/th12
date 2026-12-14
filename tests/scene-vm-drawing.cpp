#include "SceneAnimationVmDrawing.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

struct DrawTestRuntime {MainRuntimeView runtime;unsigned char tail[sizeof(StageRuntimeView)-sizeof(MainRuntimeView)];};
DrawTestRuntime g_DrawTestRuntime;
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=?g_DrawTestRuntime@@3UDrawTestRuntime@@A")
RenderBatchView *g_RenderBatch;
namespace
{
RenderBatchView *a,*b;SceneAnimationVmView *vm,*parent;
AnimationSpriteView sprite;AnimationDocumentTextureView texture;RenderVertex vertices[12];
void *methods[119];struct Device {void **methods;} device;
struct Event {char kind;const void *receiver;unsigned int key,value;};Event events[256];int eventCount;
int basic,shape,callbacks;bool flipGlobal,changeMode,changeGeometry;
int newShapeMode;
unsigned int firstColor,secondColor,primitiveCount;D3DPRIMITIVETYPE primitiveType;const void *primitiveVertices;
float px,py,pw,ph,pa;int pointCount;
void Log(char kind,const void *receiver=0,unsigned int key=0,unsigned int value=0)
{assert(eventCount<256);events[eventCount].kind=kind;events[eventCount].receiver=receiver;events[eventCount].key=key;events[eventCount++].value=value;}
AnimationDrawRendererView &State(RenderBatchView *r){return *reinterpret_cast<AnimationDrawRendererView *>(r);}
SceneVmGeometryView &Geometry(SceneAnimationVmView *v){return *reinterpret_cast<SceneVmGeometryView *>(v);}
void Mode(int mode){vm->flags.value=(static_cast<unsigned int>(mode)<<23)|3;}
void Reset()
{
    memset(a,0,sizeof(AnimationDrawRendererView));memset(b,0,sizeof(AnimationDrawRendererView));
    memset(vm,0,sizeof(*vm));memset(parent,0,sizeof(*parent));memset(&sprite,0,sizeof(sprite));memset(&texture,0,sizeof(texture));
    memset(&g_DrawTestRuntime,0,sizeof(g_DrawTestRuntime));g_MainRuntime.d3dDevice=&device;
    sprite.texture=&texture;texture.texture=reinterpret_cast<IDirect3DTexture9 *>(0x1234);
    vm->sprite=&sprite;vm->color=0xff112233;vm->flags.value=3;Geometry(vm).vertices=vertices;Geometry(vm).pointCount=3;
    g_RenderBatch=b;eventCount=callbacks=0;basic=shape=-1;flipGlobal=changeMode=changeGeometry=false;newShapeMode=18;
}
HRESULT WINAPI SetState(IDirect3DDevice9 *,D3DRENDERSTATETYPE key,DWORD value)
{Log('S',0,key,value);if(key==D3DRS_FOGENABLE)assert(StageRuntime(&g_MainRuntime).fogEnabled==static_cast<int>(value));return value==TRUE && key==D3DRS_FOGENABLE?S_FALSE:S_OK;}
HRESULT WINAPI SetTexture(IDirect3DDevice9 *,DWORD stage,IDirect3DBaseTexture9 *value)
{assert(stage==0 && value==texture.texture);Log('T');return S_OK;}
HRESULT WINAPI SetFvf(IDirect3DDevice9 *,DWORD value){assert(value==0x144);Log('V');return S_OK;}
HRESULT WINAPI SetStage(IDirect3DDevice9 *,DWORD stage,D3DTEXTURESTAGESTATETYPE key,DWORD value)
{assert(stage==0);Log('G',0,key,value);if(flipGlobal && key==D3DTSS_ALPHAOP)g_RenderBatch=a;return S_OK;}
HRESULT WINAPI SetSampler(IDirect3DDevice9 *,DWORD,D3DSAMPLERSTATETYPE key,DWORD value){Log('M',0,key,value);return S_OK;}
HRESULT WINAPI DrawUp(IDirect3DDevice9 *,D3DPRIMITIVETYPE type,UINT count,const void *data,UINT stride)
{assert(stride==28);primitiveType=type;primitiveCount=count;primitiveVertices=data;Log('D',data,type,count);return S_OK;}
void PositionAndShapes()
{
    Reset();vm->position.x=16777216;vm->offset.x=1;vm->extraOffset.x=-16777216;
    CameraVector rounded;
    assert(GetSceneAnimationPosition(&rounded,vm)==&rounded && rounded.x==0);
    // The caller owns the result. Capture the source components before
    // publishing their corresponding words, including aliased output vectors.
    for(int alias=0;alias<4;++alias)
    {
        Reset();
        vm->position.x=16777216.0f;vm->offset.x=1.0f;vm->extraOffset.x=-16777216.0f;
        vm->position.y=-16777216.0f;vm->offset.y=-1.0f;vm->extraOffset.y=16777216.0f;
        vm->position.z=2.0f;vm->offset.z=3.0f;vm->extraOffset.z=-4.0f;
        unsigned char saved[sizeof(*vm)];memcpy(saved,vm,sizeof(saved));
        struct GuardedPosition {unsigned int before;CameraVector value;unsigned int after;} guarded;
        memset(&guarded,0xa5,sizeof(guarded));
        CameraVector *out=alias==0?&guarded.value:alias==1?&vm->position:alias==2?&vm->offset:&vm->extraOffset;
        assert(GetSceneAnimationPosition(out,vm)==out);
        assert(out->x==0.0f && out->y==0.0f && out->z==1.0f);
        if(alias!=0)
        {
            size_t offset=alias==1?offsetof(SceneAnimationVmView,position):alias==2?offsetof(SceneAnimationVmView,offset):offsetof(SceneAnimationVmView,extraOffset);
            memcpy(saved+offset,out,sizeof(*out));
        }
        assert(!memcmp(vm,saved,sizeof(saved)));
        assert(guarded.before==0xa5a5a5a5u && guarded.after==0xa5a5a5a5u);
    }
    for(int alias=0;alias<4;++alias)
    {
        Reset();
        vm->position.x=1.25f;vm->offset.x=2.5f;vm->extraOffset.x=4.0f;
        vm->position.y=-1.25f;vm->offset.y=-2.5f;vm->extraOffset.y=-4.0f;
        vm->position.z=16777216.0f;vm->offset.z=1.0f;vm->extraOffset.z=-16777216.0f;
        CameraVector local;
        CameraVector *out=alias==0?&local:alias==1?&vm->position:alias==2?&vm->offset:&vm->extraOffset;
        unsigned char saved[sizeof(*vm)];memcpy(saved,vm,sizeof(saved));
        assert(GetSceneAnimationPosition(out,vm)==out);
        assert(out->x==7.75f && out->y==-7.75f && out->z==0.0f);
        if(alias)
        {
            size_t offset=alias==1?offsetof(SceneAnimationVmView,position):alias==2?offsetof(SceneAnimationVmView,offset):offsetof(SceneAnimationVmView,extraOffset);
            memcpy(saved+offset,out,sizeof(*out));
        }
        assert(!memcmp(vm,saved,sizeof(saved)));
    }
    const int modes[]={14,18,19,20,15,16};
    for(int i=0;i<6;++i)
    {
        Reset();Mode(modes[i]);vm->color=0x00112233;vm->alternateColor=0x44556677;vm->parent=parent;
        vm->position.x=1;vm->position.y=2;vm->position.z=3;vm->offset.x=10;vm->offset.y=20;vm->extraOffset.x=100;vm->extraOffset.y=200;
        parent->position.x=4;parent->position.y=5;parent->offset.x=40;parent->offset.y=50;parent->extraOffset.x=400;parent->extraOffset.y=500;
        vm->width=2;vm->height=4;vm->scaleX=3;vm->scaleY=2;vm->rotation.z=0.25f;
        parent->scaleX=5;parent->scaleY=7;parent->rotation.z=0.5f;Geometry(vm).pointCount=-4;
        assert(DrawSceneAnimationVm(a,vm)==0 && shape==modes[i]);
        assert(px==555 && py==777 && pw==30 && pa==0.75f && firstColor==0x00112233);
        if(modes[i]!=15 && modes[i]!=16)assert(ph==56);else assert(pointCount==-4);
        if(modes[i]==15 || modes[i]==18 || modes[i]==20)assert(secondColor==0x44556677);
    }
    Reset();Mode(14);vm->color=0;vm->width=2;vm->height=4;vm->scaleX=vm->scaleY=1;changeMode=true;
    assert(DrawSceneAnimationVm(a,vm)==0 && shape==18 && pw==2 && ph==4 && firstColor==0x01020304 && secondColor==0x05060708);

    // Position, dimensions and angle are local snapshots before world-state
    // application, whereas the second mode and color reads are live.
    for(int i=0;i<6;++i)
    {
        Reset();Mode(modes[i]);vm->parent=0;
        vm->position.x=2;vm->position.y=3;
        vm->offset.x=4;vm->offset.y=5;vm->extraOffset.x=6;vm->extraOffset.y=7;
        vm->width=2;vm->height=4;vm->scaleX=-3;vm->scaleY=2;vm->rotation.z=0.25f;
        Geometry(vm).pointCount=12;
        changeMode=true;newShapeMode=i<4?modes[(i+1)%4]:modes[9-i];
        assert(DrawSceneAnimationVm(a,vm)==0 && shape==newShapeMode);
        assert(px==12 && py==15 && pw==-6 && pa==0.25f && firstColor==0x01020304);
        if(i<4)assert(ph==8);
        else assert(pointCount==17);
        if(newShapeMode==15 || newShapeMode==18 || newShapeMode==20)assert(secondColor==0x05060708);
        assert(eventCount==2 && events[0].kind=='A' && events[1].kind=='P');
    }
}
void Dispatch()
{
    for(int mode=0;mode<=8;++mode)
    {Reset();Mode(mode);assert(DrawSceneAnimationVm(a,vm)==100+mode && basic==mode);eventCount=0;vm->color=0;assert(DrawSceneAnimationVm(a,vm)==-1 && !eventCount);}
    Reset();Mode(10);vm->color=0;assert(DrawSceneAnimationVm(a,vm)==0 && !eventCount);
    Mode(31);assert(DrawSceneAnimationVm(a,vm)==0 && !eventCount);vm->flags.value=0;assert(DrawSceneAnimationVm(a,vm)==-1);
    Reset();Mode(17);StageRuntime(&g_MainRuntime).fogEnabled=1;
    assert(DrawSceneAnimationVm(a,vm)==0 && basic==8 && !StageRuntime(&g_MainRuntime).fogEnabled);
    assert(events[0].kind=='W');
    Reset();Mode(17);assert(DrawSceneAnimationVm(a,vm)==0 && !StageRuntime(&g_MainRuntime).fogEnabled);
    assert(events[0].kind=='F' && events[0].receiver==b && events[1].kind=='S' && events[1].value==TRUE);
    Reset();StageRuntime(&g_MainRuntime).fogEnabled=2;assert(EnableRuntimeFog(&g_MainRuntime)==S_FALSE && StageRuntime(&g_MainRuntime).fogEnabled==1);
    eventCount=0;assert(EnableRuntimeFog(&g_MainRuntime)==0 && !eventCount);
}
void StripsAndFans()
{
    Reset();a->quadCount=1;assert(DrawSceneAnimationVertexStrip(a,vm,vertices,6)==0);
    assert(events[0].kind=='F' && events[0].receiver==a && events[1].kind=='T' && events[2].kind=='V');
    assert(State(a).geometry==3 && g_RenderBatch==b && b->textureStageMode==1 && !a->textureStageMode);
    assert(State(a).applications==1 && primitiveType==D3DPT_TRIANGLESTRIP && primitiveCount==4 && primitiveVertices==vertices);
    int saved=eventCount;vm->color=0;vm->alternateColor=0xff000000;assert(DrawSceneAnimationVertexStrip(a,vm,vertices,6)==-1 && eventCount==saved);
    Reset();flipGlobal=true;assert(DrawSceneAnimationVertexStrip(a,vm,vertices,0)==0 && primitiveCount==0xfffffffeu);
    assert(g_RenderBatch==a && a->textureStageMode==1 && !b->textureStageMode);
    Reset();vm->flags.value=0;vm->color=0;a->quadCount=1;b->textureStageMode=7;
    assert(DrawSceneAnimationVertexFan(a,vm,vertices,6)==0 && primitiveType==D3DPT_TRIANGLEFAN && primitiveCount==4);
    assert(State(a).geometry==1 && b->textureStageMode==7);
    int globalFlush=-1;for(int i=0;i<eventCount;++i)if(events[i].kind=='F' && events[i].receiver==b)globalFlush=i;
    assert(globalFlush>=0 && events[globalFlush+1].kind=='S' && events[globalFlush+1].key==D3DRS_ZWRITEENABLE && events[globalFlush+1].value==FALSE);
    Reset();changeGeometry=true;assert(DrawSceneAnimationVertexFan(a,vm,vertices,6)==0 && State(a).geometry==1);
    for(int i=0;i<eventCount;++i)assert(events[i].kind!='G');
    for(int mode=9;mode<=13;++mode)if(mode!=10)
    {Reset();Mode(mode);assert(DrawSceneAnimationVm(a,vm)==0 && primitiveCount==4 && primitiveType==(mode==11?D3DPT_TRIANGLEFAN:D3DPT_TRIANGLESTRIP));}
}
int __fastcall BeforeDraw(SceneAnimationVmView *self)
{assert(self==vm && g_MainRuntime.criticalDepth[9]==1);++callbacks;Geometry(self).pointCount=4;return 0;}
void Layers()
{
    Reset();Mode(9);vm->unknown48c=reinterpret_cast<unsigned int>(BeforeDraw);
    reinterpret_cast<SceneVmRegistryView *>(a)->layers[3].nextInDrawLayer=vm;
    vm->nextInDrawLayer=parent;parent->flags.value=0x10000003;parent->unknown48c=reinterpret_cast<unsigned int>(BeforeDraw);
    g_MainRuntime.flags=0x8000;InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    assert(DrawSceneAnimationLayer(a,3)==1 && callbacks==1 && primitiveCount==6 && !g_MainRuntime.criticalDepth[9]);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    callbacks=0;assert(DrawSceneAnimationVm(a,vm)==0 && !callbacks);
}
int Basic(int mode,RenderBatchView *renderer,AnimationVmView *input)
{assert(renderer==a && input==reinterpret_cast<AnimationVmView *>(vm));basic=mode;Log(mode==8?'W':'B');if(mode==8 && ((vm->flags.value>>23)&31)==17)assert(StageRuntime(&g_MainRuntime).fogEnabled==1);return 100+mode;}
void Shape(int mode,RenderBatchView *renderer,unsigned int color,unsigned int other,float x,float y,float w,float h,float angle,int count=0)
{assert(renderer==a);shape=mode;firstColor=color;secondColor=other;px=x;py=y;pw=w;ph=h;pa=angle;pointCount=count;Log('P');}
}
// Explicit services for still-open rendering owners; maintained draw-state,
// strip/fan, position, fog and layer owners are linked into this program.
void __stdcall FlushRenderBatch(RenderBatchView *renderer){Log('F',renderer);renderer->quadCount=0;if(changeGeometry)State(a).geometry=1;}
void RenderBatchView::ApplyAnimationVmWorldState(AnimationVmView *input)
{assert(this==a && input==reinterpret_cast<AnimationVmView *>(vm));Log('A');if(changeMode){Mode(newShapeMode);vm->color=0x01020304;vm->alternateColor=0x05060708;vm->width=99;vm->height=101;vm->rotation.z=2;vm->position.x=999;vm->position.y=999;Geometry(vm).pointCount=17;}}
#define BASIC(name,mode) int __stdcall name(RenderBatchView *r,AnimationVmView *v){return Basic(mode,r,v);}
BASIC(DrawUnrotatedAnimationVm,0) BASIC(DrawAdaptiveAnimationVm,1) BASIC(DrawUnroundedAnimationVm,2)
BASIC(DrawAdaptiveUnroundedAnimationVm,3) BASIC(DrawBillboardAnimationVm,4) BASIC(DrawProjectedAnimationVm,5)
BASIC(DrawFoggedBillboardAnimationVm,6) BASIC(DrawFoggedProjectedAnimationVm,7) BASIC(DrawWorldAnimationVm,8)
int __stdcall DrawScenePrimitive14(RenderBatchView *r,unsigned int c,float x,float y,float w,float h,float t){Shape(14,r,c,0,x,y,w,h,t);return 0;}
int __stdcall DrawScenePrimitive18(RenderBatchView *r,unsigned int c,unsigned int d,float x,float y,float w,float h,float t){Shape(18,r,c,d,x,y,w,h,t);return 0;}
int __stdcall DrawScenePrimitive19(RenderBatchView *r,unsigned int c,float x,float y,float w,float h,float t){Shape(19,r,c,0,x,y,w,h,t);return 0;}
int __stdcall DrawScenePrimitive20(RenderBatchView *r,unsigned int c,unsigned int d,float x,float y,float w,float h,float t){Shape(20,r,c,d,x,y,w,h,t);return 0;}
int __stdcall DrawScenePrimitive15(RenderBatchView *r,unsigned int c,float x,float y,float w,float t,int n,unsigned int d){Shape(15,r,c,d,x,y,w,0,t,n);return 0;}
int __stdcall DrawScenePrimitive16(RenderBatchView *r,float x,float y,float w,float t,int n,unsigned int c){Shape(16,r,c,0,x,y,w,0,t,n);return 0;}
int main()
{
    a=static_cast<RenderBatchView *>(calloc(1,sizeof(AnimationDrawRendererView)));b=static_cast<RenderBatchView *>(calloc(1,sizeof(AnimationDrawRendererView)));
    vm=static_cast<SceneAnimationVmView *>(calloc(1,sizeof(*vm)));parent=static_cast<SceneAnimationVmView *>(calloc(1,sizeof(*parent)));assert(a && b && vm && parent);
    device.methods=methods;methods[57]=reinterpret_cast<void *>(SetState);methods[65]=reinterpret_cast<void *>(SetTexture);methods[67]=reinterpret_cast<void *>(SetStage);
    methods[69]=reinterpret_cast<void *>(SetSampler);methods[83]=reinterpret_cast<void *>(DrawUp);methods[89]=reinterpret_cast<void *>(SetFvf);
    PositionAndShapes();Dispatch();StripsAndFans();Layers();free(vm);free(parent);free(a);free(b);return 0;
}
