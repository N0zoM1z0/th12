#include "SecondaryPulseEffect.hpp"
#include "ScenePrimitives.hpp"
#include "SceneAnimationWorld.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;
namespace
{
RenderBatchView *a,*b;
unsigned char vmStorage[sizeof(SceneAnimationVmView)+16];
SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(vmStorage);
SecondaryPulseEffectView effect,replacement;
void *methods[119];struct Device { void **methods; } device;
bool mutate;
struct Submission
{
    D3DPRIMITIVETYPE type;
    UINT count,stride;
    const void *pointer;
    ScenePrimitiveVertex vertices[34];
} submissions[4];
int draws,stateChanges,samplerChanges,stageChanges,fvfChanges,zWrites;
AnimationDrawRendererView &State(RenderBatchView *r)
{ return *reinterpret_cast<AnimationDrawRendererView *>(r); }
ScenePrimitiveRendererView &Buffer(RenderBatchView *r)
{ return *reinterpret_cast<ScenePrimitiveRendererView *>(r); }
ScenePrimitiveVertex *Start(RenderBatchView *r)
{ return reinterpret_cast<ScenePrimitiveVertex *>(reinterpret_cast<unsigned char *>(r)+0x8356b0); }
HRESULT WINAPI SetState(IDirect3DDevice9 *,D3DRENDERSTATETYPE key,DWORD value)
{
    ++stateChanges;
    if(key==D3DRS_ZWRITEENABLE) { assert(value==FALSE);++zWrites; }
    if(mutate && key==D3DRS_SRCBLEND)
    {
        mutate=false;g_RenderBatch=b;vm->generatedVertices=&replacement;
        effect.position.x=-17.25f;effect.position.y=-31.5f;effect.radius=-2;
        effect.center.value=0x7f102030;effect.edge.value=0x80112233;
    }
    return E_FAIL;
}
HRESULT WINAPI Sampler(IDirect3DDevice9 *,DWORD stage,D3DSAMPLERSTATETYPE key,DWORD value)
{
    assert(!stage && (key==D3DSAMP_MAGFILTER || key==D3DSAMP_MINFILTER) && value==D3DTEXF_POINT);
    ++samplerChanges;return E_FAIL;
}
HRESULT WINAPI Stage(IDirect3DDevice9 *,DWORD stage,D3DTEXTURESTAGESTATETYPE,DWORD)
{ assert(!stage);++stageChanges;return E_FAIL; }
HRESULT WINAPI Fvf(IDirect3DDevice9 *,DWORD value)
{ assert(value==0x144 || value==0x44);++fvfChanges;return E_FAIL; }
HRESULT WINAPI DrawUp(IDirect3DDevice9 *,D3DPRIMITIVETYPE type,UINT count,const void *data,UINT stride)
{
    assert(draws<4);Submission &s=submissions[draws++];
    s.type=type;s.count=count;s.stride=stride;s.pointer=data;
    if(type==D3DPT_TRIANGLEFAN)
    {
        assert(count==32 && stride==20);memcpy(s.vertices,data,sizeof(s.vertices));
    }
    else assert(type==D3DPT_TRIANGLELIST && stride==28 && count==2);
    return E_FAIL;
}
void Reset()
{
    memset(a,0,sizeof(AnimationDrawRendererView));memset(b,0,sizeof(AnimationDrawRendererView));
    memset(vmStorage,0,sizeof(vmStorage));memset(&effect,0,sizeof(effect));
    memset(&replacement,0xcc,sizeof(replacement));g_RenderBatch=a;
    g_MainRuntime.d3dDevice=&device;vm->generatedVertices=&effect;
    vm->flags.value=0x20;vm->flags2=2;vm->color=0x80402010;
    effect.position.x=10;effect.position.y=20;effect.position.z=30;effect.radius=8;
    effect.center.value=0x80402010;effect.edge.value=0x55112233;
    Buffer(a).next=Start(a);Buffer(b).next=Start(b);
    draws=stateChanges=samplerChanges=stageChanges=fvfChanges=zWrites=0;mutate=false;
}
void Near(float actual,float expected)
{ assert(fabs(static_cast<double>(actual)-expected)<0.0001); }
void CheckFan(const Submission &s)
{
    assert(s.type==D3DPT_TRIANGLEFAN && s.count==32 && s.stride==20);
    Near(s.vertices[0].position.x,effect.position.x);Near(s.vertices[0].position.y,effect.position.y);
    assert(s.vertices[0].color==effect.center.value);
    for(int i=0;i<34;++i)
    {
        assert(s.vertices[i].z==0 && s.vertices[i].rhw==1);
        if(i)assert(s.vertices[i].color==effect.edge.value);
    }
    Near(s.vertices[1].position.x,effect.position.x+effect.radius);
    Near(s.vertices[1].position.y,effect.position.y);
    Near(s.vertices[9].position.x,effect.position.x);
    Near(s.vertices[9].position.y,effect.position.y+effect.radius);
    Near(s.vertices[17].position.x,effect.position.x-effect.radius);
    Near(s.vertices[17].position.y,effect.position.y);
    Near(s.vertices[25].position.x,effect.position.x);
    Near(s.vertices[25].position.y,effect.position.y-effect.radius);
    Near(s.vertices[33].position.x,effect.position.x+effect.radius);
    Near(s.vertices[33].position.y,effect.position.y);
}
void Examples()
{
    Reset();a->textureStageMode=7;a->quadCount=1;
    a->batchStart=a->vertices;a->nextVertex=a->vertices+6;
    SecondaryPulseEffectView before=effect;unsigned char oldVm[sizeof(vmStorage)];memcpy(oldVm,vmStorage,sizeof(vmStorage));
    assert(DrawSecondaryPulseEffect(vm)==0 && draws==2);
    assert(submissions[0].type==D3DPT_TRIANGLELIST && submissions[0].pointer==a->vertices);
    CheckFan(submissions[1]);assert(submissions[1].pointer==Start(a));
    assert(Buffer(a).next==Start(a)+34 && a->drawCalls==2 && State(a).applications==1);
    assert(!a->quadCount && a->batchStart==a->nextVertex);
    assert(stateChanges==5 && zWrites==1 && samplerChanges==2 && stageChanges==8 && fvfChanges==2);
    assert(!memcmp(&before,&effect,sizeof(effect)) && !memcmp(oldVm,vmStorage,sizeof(vmStorage)));

    Reset();effect.radius=-2;effect.edge.bytes.alpha=0;
    assert(DrawSecondaryPulseEffect(vm)==0 && draws==1);CheckFan(submissions[0]);
    Reset();effect.radius=0;assert(DrawSecondaryPulseEffect(vm)==0 && draws==1);CheckFan(submissions[0]);

    Reset();mutate=true;
    assert(DrawSecondaryPulseEffect(vm)==0 && draws==1 && g_RenderBatch==b);
    assert(vm->generatedVertices==&replacement && submissions[0].pointer==Start(b));
    CheckFan(submissions[0]);
    assert(State(a).applications==1 && !State(b).applications && !a->drawCalls && b->drawCalls==1);
    assert(Buffer(a).next==Start(a) && Buffer(b).next==Start(b)+34);

    before=effect;memcpy(oldVm,vmStorage,sizeof(vmStorage));
    assert(ReleaseSecondaryPulseEffect(vm)==0);
    assert(HandleSecondaryPulseEvent(reinterpret_cast<AnimationEventVmView *>(vm),-32768)==0);
    assert(!memcmp(&before,&effect,sizeof(effect)) && !memcmp(oldVm,vmStorage,sizeof(vmStorage)));
    assert(ReleaseSecondaryPulseEffect(0)==0 && HandleSecondaryPulseEvent(0,32767)==0);
}
}
int main()
{
    a=static_cast<RenderBatchView *>(calloc(1,sizeof(AnimationDrawRendererView)));
    b=static_cast<RenderBatchView *>(calloc(1,sizeof(AnimationDrawRendererView)));assert(a && b);
    device.methods=methods;methods[57]=reinterpret_cast<void *>(SetState);
    methods[69]=reinterpret_cast<void *>(Sampler);methods[67]=reinterpret_cast<void *>(Stage);
    methods[89]=reinterpret_cast<void *>(Fvf);methods[83]=reinterpret_cast<void *>(DrawUp);
    Examples();free(a);free(b);return 0;
}
