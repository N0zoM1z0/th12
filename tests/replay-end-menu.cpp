#include "ReplayEndMenu.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "RuntimeSceneOwners.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "SoundQueue.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime;
SoundManagerQueueView g_SoundManagerQueue;
float g_AnimationTimeScale;
unsigned int g_RuntimeSceneLoading;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
void *g_SessionOwner4510,*g_SessionOwner43e4;

namespace
{
union OwnerStorage { double alignment;unsigned char bytes[0x2e0]; } owners[2];
struct FileSource { unsigned char unknown[0x6d44];void *file; } sources[2];
SceneAnimationFileView files[3],expectedFiles[3];
unsigned char scriptByte,*scripts[128];
SceneVmRegistryView *registry;
RuntimeSessionUpdateView sessions[2],expectedSessions[2];
unsigned char expectedOwners[2][0x2e0],expectedRuntime[sizeof(MainRuntimeView)];
SoundManagerQueueView expectedSound;
int order,executions,cases,expectedDepth;
bool menu,mutation,dropLock;
template<class T> T &At(void *p,size_t offset)
{return *reinterpret_cast<T *>(static_cast<unsigned char *>(p)+offset);}
SessionReplayOwnerView *Owner(int i=0){return reinterpret_cast<SessionReplayOwnerView *>(owners[i].bytes);}
ReplayEndMenuFieldsView &Fields(int i=0){return *reinterpret_cast<ReplayEndMenuFieldsView *>(owners[i].bytes);}
void Setup()
{
    memset(registry,0,sizeof(*registry));g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    SceneVmPoolView *pool=reinterpret_cast<SceneVmPoolView *>(registry);
    for(int i=0;i<8;++i)
    {
        SceneAnimationVmView *vm=new(&pool->vms[i])SceneAnimationVmView;
        vm->layer=31+i;vm->offset.x=-9;vm->offset.y=17;vm->offset.z=33;vm->flags2=0x40;
    }
    memset(scripts,0,sizeof(scripts));scripts[75]=scripts[104]=&scriptByte;
    memset(files,0xa5,sizeof(files));
    for(int i=0;i<3;++i){files[i].scripts=scripts;files[i].index=0x12340000+i;files[i].busy=0;files[i].unknown130=11+i;}
    memset(owners,0xa5,sizeof(owners));memset(sessions,0xa5,sizeof(sessions));
    for(int i=0;i<2;++i)
    {
        Owner(i)->firstTime.flags=0x20;Owner(i)->secondTime.flags=0x40;
        Owner(i)->firstTime.scale=reinterpret_cast<float *>(0x12340000);
        Owner(i)->secondTime.scale=reinterpret_cast<float *>(0x56780000);
    }
    sources[0].file=&files[1];sources[1].file=&files[2];
    At<void *>(&g_MainRuntime,0x588)=&files[0];g_MainRuntime.flags=0;
    g_SessionOwner4510=Owner();g_SessionOwner43e4=&sources[0];
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[0]);
    g_AnimationTimeScale=-2.5f;g_RuntimeSceneLoading=0xabcdef01;
    memset(&g_SoundManagerQueue,0xa5,sizeof(g_SoundManagerQueue));
    menu=mutation=dropLock=false;order=executions=expectedDepth=0;
}
void ExpectedTimer(SceneVmTimer &timer)
{
    if(!(timer.flags&1u)){timer.scale=&g_AnimationTimeScale;timer.flags|=1u;}
    timer.previous=-1;timer.current=0;timer.fraction=0.0f;
}
void Menu(unsigned int firstFlags,unsigned int secondFlags,bool change,bool locking)
{
    Setup();menu=true;mutation=change;expectedDepth=locking?1:0;
    g_MainRuntime.flags=locking?0x8000u:0;
    Owner()->firstTime.flags=firstFlags;Owner()->secondTime.flags=secondFlags;
    memcpy(expectedOwners,owners,sizeof(owners));memcpy(expectedSessions,sessions,sizeof(sessions));
    memcpy(expectedFiles,files,sizeof(files));memcpy(expectedRuntime,&g_MainRuntime,sizeof(g_MainRuntime));expectedSound=g_SoundManagerQueue;
    SessionReplayOwnerView *expected=reinterpret_cast<SessionReplayOwnerView *>(expectedOwners[0]);
    ReplayEndMenuFieldsView &fields=*reinterpret_cast<ReplayEndMenuFieldsView *>(expectedOwners[0]);
    expected->unknown004=2;ExpectedTimer(expected->firstTime);ExpectedTimer(expected->secondTime);
    expectedSessions[0].flags|=0x10u;
    fields.backgroundId.value=1;fields.menuId.value=2;fields.animationFile=&files[change?2:1];
    fields.savedTimeScale=change?-0.0f:-2.5f;fields.savedLoading=change?0x12345678u:0xabcdef01u;
    ++expectedFiles[0].unknown130;++expectedFiles[change?2:1].unknown130;
    ++cases;ShowReplayEndMenu();
    assert(order==6 && executions==2 && g_AnimationTimeScale==1.0f && !g_RuntimeSceneLoading);
    assert(!memcmp(expectedOwners,owners,sizeof(owners)) && !memcmp(expectedSessions,sessions,sizeof(sessions)));
    assert(!memcmp(expectedFiles,files,sizeof(files)) && !memcmp(expectedRuntime,&g_MainRuntime,sizeof(g_MainRuntime)));
    assert(!memcmp(&expectedSound,&g_SoundManagerQueue,sizeof(expectedSound)));
    SceneAnimationVmView *first=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(1)));
    SceneAnimationVmView *second=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,AnimationVmId(2)));
    assert(first && second && first->file==&files[0] && second->file==&files[change?2:1]);
    assert(first->scriptId==75 && second->scriptId==104 && first->layer==31 && second->layer==32);
    assert(registry->second==&first->updateNode && registry->secondTail==&second->updateNode && !registry->first);
    assert(first->updateNode.next==&second->updateNode && second->updateNode.previous==&first->updateNode);
    assert(g_SessionOwner4510==Owner(change?1:0));
}
}

int __stdcall ExecuteAnimationVm(AnimationVmView *raw)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(raw);++executions;
    assert(vm->offset.x==0 && vm->offset.y==0 && vm->offset.z==0 && !vm->flags2);
    assert(vm->time.previous==-1 && !vm->time.current && vm->time.fraction==0 && vm->time.scale==&g_AnimationTimeScale);
    assert(g_MainRuntime.criticalDepth[9]==expectedDepth);
    if(menu)
    {
        assert(Owner()->unknown004==2 && Owner()->firstTime.previous==-1 && Owner()->secondTime.previous==-1);
        assert(sessions[0].flags==(0xa5a5a5a5u|0x10u));
        if(executions==1){assert(order==0 && vm->scriptId==75);order=1;}
        else{assert(order==2 && vm->scriptId==104 && Fields().backgroundId.value==1);order=3;}
        if(mutation && executions==1)
        {
            g_SessionOwner4510=Owner(1);
            g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&sessions[1]);
        }
    }
    if(dropLock)g_MainRuntime.flags&=~0x8000u;
    return -123;
}

void __stdcall PrepareReplayMenuAnimation(AnimationVmId id)
{
    assert(menu && order==1 && id.value==1 && Fields().backgroundId.value==id.value);
    assert(Fields().menuId.value==0xa5a5a5a5u && !g_MainRuntime.criticalDepth[9]);order=2;
    if(mutation)g_SessionOwner43e4=&sources[1];
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id,short event)
{
    assert(menu && order==3 && id.value==2 && event==3 && Fields().menuId.value==2);
    assert(Fields().animationFile==&files[mutation?2:1] && !g_MainRuntime.criticalDepth[9]);order=4;
}
void __cdecl StopSessionSoundEffects()
{
    assert(menu && order==4);order=5;
    if(mutation){g_AnimationTimeScale=-0.0f;g_RuntimeSceneLoading=0x12345678u;}
}
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *self,int opcode,int value,const char *text)
{
    assert(menu && order==5 && self==&g_SoundManagerQueue && opcode==6 && value==0);
    assert(text==g_ReplayEndMenuPauseCommand && !strcmp(text,"Pause"));order=6;
    assert(Fields().savedLoading==0xa5a5a5a5u);
}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    registry=static_cast<SceneVmRegistryView *>(malloc(sizeof(*registry)));assert(registry);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    Menu(0x20,0x40,false,false);Menu(0x21,0x40,false,true);
    Menu(0x20,0x41,false,true);Menu(0x21,0x41,false,false);Menu(0x20,0x40,true,true);
    for(int kind=0;kind<3;++kind)
    {
        Setup();g_MainRuntime.flags=kind?0x8000u:0;expectedDepth=kind?1:0;dropLock=kind==2;
        ++cases;AnimationVmId id=CreateReplayMenuAnimation(&files[0],75);
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,id));
        assert(id.value==1 && vm && vm->file==&files[0] && vm->layer==31 && files[0].unknown130==12 && executions==1);
        assert(!vm->offset.x && !vm->offset.y && !vm->offset.z && registry->second==&vm->updateNode && !registry->first);
        assert(g_MainRuntime.criticalDepth[9]==(dropLock?1:0));
        if(dropLock){LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);--g_MainRuntime.criticalDepth[9];}
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);free(registry);
    printf("Replay end-menu owner/timer/animation/command/reload protocols passed (%d cases)\n",cases);
    return 0;
}
