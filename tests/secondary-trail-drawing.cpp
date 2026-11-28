#include "SecondaryTrailCallbacks.hpp"
#include "ScenePrimitives.hpp"
#include "SceneAnimationWorld.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;

namespace
{
RenderBatchView *a,*b;
unsigned char vmStorage[sizeof(SceneAnimationVmView)];
SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(vmStorage);
SecondaryTrailEffectView effect,replacement;
void *methods[119];struct Device { void **methods; } device;
bool mutate;
struct Submission
{
    D3DPRIMITIVETYPE type;
    UINT count,stride;
    const void *pointer;
    ScenePrimitiveVertex vertices[16];
} submissions[4];
int draws,stateChanges,samplerChanges,stageChanges,fvfChanges;
AnimationDrawRendererView &State(RenderBatchView *r)
{ return *reinterpret_cast<AnimationDrawRendererView *>(r); }
SceneWorldRendererView &World(RenderBatchView *r)
{ return *reinterpret_cast<SceneWorldRendererView *>(r); }
ScenePrimitiveRendererView &Buffer(RenderBatchView *r)
{ return *reinterpret_cast<ScenePrimitiveRendererView *>(r); }
ScenePrimitiveVertex *Start(RenderBatchView *r)
{ return reinterpret_cast<ScenePrimitiveVertex *>(reinterpret_cast<unsigned char *>(r)+0x8356b0); }

HRESULT WINAPI SetState(IDirect3DDevice9 *,D3DRENDERSTATETYPE key,DWORD)
{
    ++stateChanges;
    if(mutate && key==D3DRS_SRCBLEND)
    {
        mutate=false;g_RenderBatch=b;vm->generatedVertices=&replacement;
        effect.time.current=3;effect.colors[1].value=0xdeadbeef;
    }
    return E_FAIL;
}
HRESULT WINAPI Sampler(IDirect3DDevice9 *,DWORD stage,D3DSAMPLERSTATETYPE key,DWORD value)
{
    assert(stage==0 && (key==D3DSAMP_MAGFILTER || key==D3DSAMP_MINFILTER));
    assert(value==D3DTEXF_POINT);++samplerChanges;return E_FAIL;
}
HRESULT WINAPI Stage(IDirect3DDevice9 *,DWORD stage,D3DTEXTURESTAGESTATETYPE,DWORD)
{ assert(stage==0);++stageChanges;return E_FAIL; }
HRESULT WINAPI Fvf(IDirect3DDevice9 *,DWORD value)
{ assert(value==0x144 || value==0x44);++fvfChanges;return E_FAIL; }
HRESULT WINAPI DrawUp(IDirect3DDevice9 *,D3DPRIMITIVETYPE type,UINT count,
    const void *data,UINT stride)
{
    assert(draws<4);Submission &s=submissions[draws++];
    s.type=type;s.count=count;s.stride=stride;s.pointer=data;
    if(type==D3DPT_LINESTRIP)
    {
        assert(stride==20 && (count<16 || count==0xffffffffu));
        unsigned int vertices=count+1;
        memcpy(s.vertices,data,vertices*sizeof(ScenePrimitiveVertex));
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
    effect.time.current=4;
    for(int i=0;i<16;++i)
    {
        effect.points[i].x=static_cast<float>(i*3+1);
        effect.points[i].y=static_cast<float>(i*7+2);
        effect.colors[i].value=0xff123400u+i;
    }
    Buffer(a).next=Start(a);Buffer(b).next=Start(b);
    draws=stateChanges=samplerChanges=stageChanges=fvfChanges=0;mutate=false;
}
void CheckLine(const Submission &s,int count)
{
    assert(s.type==D3DPT_LINESTRIP && s.count==static_cast<unsigned int>(count-1) && s.stride==20);
    for(int i=0;i<count;++i)
    {
        const ScenePrimitiveVertex &v=s.vertices[i];
        assert(v.position.x==effect.points[i].x && v.position.y==effect.points[i].y);
        assert(v.z==0 && v.rhw==1 && v.color==effect.colors[i].value);
    }
}
void Examples()
{
    Reset();a->textureStageMode=7;a->quadCount=1;
    a->batchStart=a->vertices;a->nextVertex=a->vertices+6;
    SecondaryTrailEffectView before=effect;
    unsigned char originalVm[sizeof(vmStorage)];memcpy(originalVm,vmStorage,sizeof(vmStorage));
    assert(DrawSecondaryTrailEffect(vm)==0);
    assert(draws==2 && submissions[0].type==D3DPT_TRIANGLELIST && submissions[0].pointer==a->vertices);
    CheckLine(submissions[1],4);
    assert(submissions[1].pointer==Start(a) && Buffer(a).next==Start(a)+4);
    assert(a->drawCalls==2 && State(a).applications==1 && !a->quadCount && a->batchStart==a->nextVertex);
    assert(stateChanges==4 && samplerChanges==2 && stageChanges==8 && fvfChanges==2);
    assert(!memcmp(&before,&effect,sizeof(effect)) && !memcmp(originalVm,vmStorage,sizeof(vmStorage)));

    // World state still applies when the strict polyline capacity test rejects.
    Reset();State(a).blend=1;State(a).pointFilter=1;World(a).textureFactor=vm->color;
    Buffer(a).next=reinterpret_cast<ScenePrimitiveVertex *>(&Buffer(a).next)-5;
    ScenePrimitiveVertex *end=Buffer(a).next;
    assert(DrawSecondaryTrailEffect(vm)==0 && !draws && !stateChanges && !samplerChanges);
    assert(!stageChanges && !fvfChanges && Buffer(a).next==end && State(a).applications==1);

    // No invented zero-count guard: the SDK sees the native unsigned -1 count.
    Reset();effect.time.current=0;
    assert(DrawSecondaryTrailEffect(vm)==0 && draws==1);
    assert(submissions[0].count==0xffffffffu && Buffer(a).next==Start(a));

    // World-state SDK calls can change globals and the VM's generated-data slot.
    // The captured old record survives, while its count/colors are read afterward.
    Reset();mutate=true;
    assert(DrawSecondaryTrailEffect(vm)==0 && vm->generatedVertices==&replacement && g_RenderBatch==b);
    assert(draws==1 && submissions[0].pointer==Start(b));CheckLine(submissions[0],3);
    assert(State(a).applications==1 && !State(b).applications && !a->drawCalls && b->drawCalls==1);
    assert(Buffer(a).next==Start(a) && Buffer(b).next==Start(b)+3);

    // Exercise the actual separate native return-zero callback owners.
    before=effect;memcpy(originalVm,vmStorage,sizeof(vmStorage));
    assert(ReleaseSecondaryTrailEffect(vm)==0);
    assert(HandleSecondaryTrailEvent(reinterpret_cast<AnimationEventVmView *>(vm),-32768)==0);
    assert(!memcmp(&before,&effect,sizeof(effect)) && !memcmp(originalVm,vmStorage,sizeof(vmStorage)));
    assert(ReleaseSecondaryTrailEffect(0)==0 && HandleSecondaryTrailEvent(0,32767)==0);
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
