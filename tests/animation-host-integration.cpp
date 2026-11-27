#include "SessionHostEvents.hpp"
#include "SessionLowerCleanup.hpp"
#include "AnimationVmExecutionState.hpp"
#include "AsciiSceneLifetime.hpp"
#include "ProjectedAnimation.hpp"
#include "FoggedAnimation.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>

MainRuntimeView g_MainRuntime = {0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
RandomStateView g_PrimaryRandomState = {0x1234, 0, 0};
RandomStateView g_TextRandomState = {0x5678, 0, 0};
CameraVector g_AnimationExternalVector = {1.0f, 2.0f, 3.0f};
float g_AnimationTimeScale = 1.0f;
RenderVertex g_AnimationQuad[4];

// Only unexercised SDK math entrypoints are fixtures. Unexpected drawing fails
// immediately; the interpreter and every owned provider use maintained source.
static __declspec(noreturn) void UnexpectedSdkMath() { abort(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *, float) { UnexpectedSdkMath(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *, float) { UnexpectedSdkMath(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *, float) { UnexpectedSdkMath(); }
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *) { UnexpectedSdkMath(); }
extern "C" CameraVector *WINAPI D3DXVec3Project(CameraVector *, const CameraVector *,
    const D3DVIEWPORT9 *, const D3DMATRIX *, const D3DMATRIX *, const D3DMATRIX *) { UnexpectedSdkMath(); }
extern "C" FogTransformVector *WINAPI D3DXVec3Transform(FogTransformVector *, const CameraVector *, const D3DMATRIX *) { UnexpectedSdkMath(); }

void *g_SessionOwner43e4;
namespace
{
struct Command { AnimationVmInstruction header; AnimationVmOperand args[2]; };
Command programs[128][2];
unsigned char *scripts[128];
AnimationChunkHeaderView data;
AnimationSpriteView sprites[265];
SceneAnimationFileView attachedFile,asciiFile;
SessionHostStorageView *host;
SceneVmRegistryView *registry;
SceneVmPoolView *pool;
SceneAnimationVmView *Find(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(id)));
}
SessionHostEventFieldsView &Fields() { return *reinterpret_cast<SessionHostEventFieldsView *>(host); }
void Reset()
{
    memset(host,0,sizeof(*host));
    registry->first=registry->firstTail=registry->second=registry->secondTail=0;
    registry->nextId=registry->executedScripts=0;
    memset(pool->used,0,sizeof(pool->used));pool->cursor=0;
    for(int i=0;i<64;++i)pool->vms[i].Reset();
    host->attachedFile=&attachedFile;g_AsciiScene->transitionFile=&asciiFile;
    g_SessionOwner43e4=host;
}
void CheckVm(unsigned int id,int script,AnimationDocumentView *file)
{
    SceneAnimationVmView *vm=Find(id);assert(vm);
    AnimationVmExecutionView *full=reinterpret_cast<AnimationVmExecutionView *>(vm);
    assert(vm->scriptId==script && vm->layer==23 && vm->file==file);
    assert(full->integers[0]==script && full->time.current==1);
    assert(full->instruction==&programs[script][1].header);
}
void Digits(int value)
{
    Reset();DispatchSessionHostEvent(host,0,value);
    CheckVm(host->transitionIds[0],0x2b,&attachedFile);
    int significant=0,divisor=10000000;
    for(int i=0;i<8;++i)
    {
        unsigned int id=host->animationIds[i];CheckVm(id,i+5,&asciiFile);
        SceneAnimationVmView *vm=Find(id);
        int digit=value/divisor%10;if(digit)significant=1;
        assert(vm->spriteId==digit+0xf3 && (vm->flags.value&2)==(significant?2u:0u));
        assert(vm->width==sprites[digit+0xf3].width);divisor/=10;
    }
    const int thresholds[2]={1000000,1000};
    for(int i=0;i<2;++i)
    {
        unsigned int id=host->animationIds[8+i];
        if(value>=thresholds[i])
        {
            CheckVm(id,13+i,&asciiFile);
            assert(Find(id)->spriteId==0x101);
        }
        else assert(!id);
    }
    assert(Fields().effectActive==1);CheckVm(Fields().effectId,0x4e,&attachedFile);
    assert(registry->executedScripts==10u+(value>=1000000)+(value>=1000));
    // A second event releases the previous transition but preserves the new one.
    SceneAnimationVmView *old=Find(host->transitionIds[0]);
    unsigned int previous=host->transitionIds[0];
    DispatchSessionHostEvent(host,6,0);
    assert(old->flags.value&0x10000000u);
    assert(host->transitionIds[0]!=previous);CheckVm(host->transitionIds[0],0x30,&attachedFile);
}
void OtherEvents()
{
    for(int event=1;event<=6;++event)
    {
        Reset();DispatchSessionHostEvent(host,event,0);
        if(event==1)
        {
            CheckVm(host->transitionIds[0],0x2c,&attachedFile);
            CheckVm(Fields().effectId,0x4e,&attachedFile);
            assert(Fields().effectActive==1 && registry->executedScripts==2);
        }
        else if(event>=2 && event<=4)
        {
            CheckVm(host->transitionIds[1],0x2b+event,&attachedFile);
            assert(registry->executedScripts==1);
        }
        else if(event==5)assert(!registry->executedScripts && !registry->first);
        else
        {
            CheckVm(host->transitionIds[0],0x30,&attachedFile);
            assert(registry->executedScripts==1);
        }
    }
}
void SettingsNotification()
{
    Reset();SessionSettingValueFieldsView settings={0};
    settings.current=95;settings.limit=100;settings.step=10;
    SessionSettingsPrefixView *view=reinterpret_cast<SessionSettingsPrefixView *>(&settings);
    assert(AdjustSessionSettingValue(view,5)==1 && settings.current==100);
    assert(!registry->executedScripts); // Equality does not notify.
    settings.current=95;
    assert(AdjustSessionSettingValue(view,6)==1 && settings.current==100);
    CheckVm(host->transitionIds[1],0x2d,&attachedFile);
    assert(registry->executedScripts==1);
    assert(AdjustSessionSettingValue(view,1)==0 && registry->executedScripts==1);
}
}
int main()
{
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    host=static_cast<SessionHostStorageView *>(calloc(1,sizeof(*host)));
    g_AsciiScene=static_cast<AsciiSceneView *>(calloc(1,sizeof(*g_AsciiScene)));
    assert(registry && host && g_AsciiScene);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);pool=reinterpret_cast<SceneVmPoolView *>(registry);
    for(int i=0;i<4096;++i)new(&pool->vms[i]) SceneAnimationVmView;
    for(int i=0;i<128;++i)
    {
        memset(programs[i],0,sizeof(programs[i]));
        programs[i][0].header.opcode=6;programs[i][0].header.byteSize=sizeof(Command);programs[i][0].header.references=1;
        programs[i][0].args[0].integer=10000;programs[i][0].args[1].integer=i;
        programs[i][1].header.opcode=0;programs[i][1].header.byteSize=sizeof(Command);programs[i][1].header.time=32767;
        scripts[i]=reinterpret_cast<unsigned char *>(programs[i]);
    }
    attachedFile.data=asciiFile.data=&data;attachedFile.scripts=asciiFile.scripts=scripts;
    attachedFile.sprites=asciiFile.sprites=sprites;
    attachedFile.index=3;asciiFile.index=5;
    for(int i=0;i<265;++i)
    {
        sprites[i].width=static_cast<float>(i+1);sprites[i].height=2;
        sprites[i].textureWidth=sprites[i].textureHeight=512;
    }
    Digits(0);Digits(123);Digits(1000);Digits(1000000);Digits(12345678);
    OtherEvents();SettingsNotification();
    free(registry);free(host);free(g_AsciiScene);return 0;
}
