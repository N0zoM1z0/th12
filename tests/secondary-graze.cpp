#include "SecondaryGraze.hpp"
#include "AnimationVmExecutionState.hpp"
#include "SceneAnimationVm.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SecondaryHostFilesView *g_SecondaryActorFiles;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1.0f;
RenderVertex g_AnimationQuad[4];
// Back the canonical prefix symbol with the complete reviewed B8h input view.
// This is data storage, not a replacement for an owned provider.
extern "C" { SecondaryGrazeSettingsView FixtureSettingsStorage; }

namespace
{
SceneVmRegistryView *registry;
SceneAnimationFileView file;
AnimationVmInstruction halt={2,sizeof(AnimationVmInstruction),0,0};
unsigned char *scripts[145];
void Reset(int count,int value,int limit)
{
    memset(registry,0,sizeof(*registry));memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int i=0;i<12;++i)g_SoundManagerQueue.effects.ids[i]=-1;
    memset(&FixtureSettingsStorage,0xa5,sizeof(FixtureSettingsStorage));
    FixtureSettingsStorage.count=count;FixtureSettingsStorage.value=value;FixtureSettingsStorage.limit=limit;
    assert(reinterpret_cast<void *>(&g_SessionSettings)==&FixtureSettingsStorage);
    file.unknown130=0;file.busy=0;scripts[144]=reinterpret_cast<unsigned char *>(&halt);
}
void CheckSound(int count,int pan)
{
    assert(g_SoundManagerQueue.effects.ids[0]==44 && g_SoundManagerQueue.effects.counts[0]==count);
    for(int i=0;i<count;++i)assert(g_SoundManagerQueue.effects.pans[0][i]==pan);
    assert(g_SoundManagerQueue.effects.ids[1]==-1);
    SoundEffectRuntimeView *effects=reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
    assert(effects[44].unknown004==static_cast<unsigned int>(-23));
    assert(!g_MainRuntime.criticalDepth[9] && g_PrimaryRandomState.calls==0 && g_TextRandomState.calls==0);
}
void CheckVm(SceneAnimationVmView *vm,const CameraVector &at)
{
    assert(vm->layer==23 && vm->scriptId==144 && vm->file==&file && vm->fileId==7);
    assert(vm->offset.x==static_cast<float>(at.x+224.0) && vm->offset.y==static_cast<float>(at.y+16.0) && vm->offset.z==at.z);
    assert(!vm->instruction && vm->color==0xffffffffu);
}
void CounterCases()
{
    const struct { int count,value,limit,newCount,newValue; } cases[]={
        {0,200,1000,1,300},
        {99999998,950,1000,99999999,1000},
        {99999999,1000,1000,99999999,1000},
        {100000000,1001,1000,100000000,1000},
        {-10,-1000,1000,-9,-900},
        {INT_MAX,INT_MAX-50,1000,INT_MAX,static_cast<int>(0x80000031u)},
        {INT_MIN,0,-500,INT_MIN+1,-500},
    };
    CameraVector at={-10.5f,20.5f,-3};
    for(unsigned int i=0;i<sizeof(cases)/sizeof(cases[0]);++i)
    {
        Reset(cases[i].count,cases[i].value,cases[i].limit);
        SecondaryGrazeSettingsView expected=FixtureSettingsStorage;
        expected.count=cases[i].newCount;expected.value=cases[i].newValue;
        RegisterSecondaryGraze(&at);
        assert(!memcmp(&expected,&FixtureSettingsStorage,sizeof(expected)));
        assert(file.unknown130==1 && registry->executedScripts==1 && registry->nextId==1);
        assert(registry->first==registry->firstTail && registry->first->vm->id==1);
        CheckVm(registry->first->vm,at);CheckSound(1,-54);
    }
}
void RepeatedAtCap()
{
    Reset(99999999,1000,1000);CameraVector at={96,2,3};
    SecondaryGrazeSettingsView copy=FixtureSettingsStorage;
    RegisterSecondaryGraze(&at);RegisterSecondaryGraze(&at);
    assert(!memcmp(&copy,&FixtureSettingsStorage,sizeof(copy)));
    assert(file.unknown130==2 && registry->executedScripts==2 && registry->nextId==2);
    assert(registry->first!=registry->firstTail && registry->first->next==registry->firstTail);
    assert(registry->firstTail->previous==registry->first);
    CheckVm(registry->first->vm,at);CheckVm(registry->firstTail->vm,at);CheckSound(2,500);
}
void RejectedScript()
{
    CameraVector at={0,0,0};
    for(int busy=0;busy<2;++busy)
    {
        Reset(1,0,1000);file.busy=busy;if(!busy)scripts[144]=0;
        RegisterSecondaryGraze(&at);
        assert(FixtureSettingsStorage.count==2 && FixtureSettingsStorage.value==100);
        assert(file.unknown130==1 && !registry->executedScripts && registry->nextId==1);
        SceneAnimationVmView *vm=registry->first->vm;
        assert(vm->id==1 && !vm->file && !vm->scriptId && !vm->layer);
        assert(!vm->offset.x && !vm->offset.y && !vm->offset.z);CheckSound(1,0);
    }
}
}
int main()
{
    // Prepared renderer/file/settings inputs. Actual owned providers execute;
    // this does not claim pool/resource bootstrap or original-game equivalence.
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    g_SecondaryActorFiles=static_cast<SecondaryHostFilesView *>(calloc(1,sizeof(SecondaryHostFilesView)));
    assert(registry && g_SecondaryActorFiles);g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    memset(&file,0,sizeof(file));file.index=7;file.scripts=scripts;
    g_SecondaryActorFiles->file=reinterpret_cast<AnimationFileView *>(&file);
    g_SoundEffectEnqueueDescriptors[44].enqueueValue=-23;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;CounterCases();RepeatedAtCap();RejectedScript();
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(registry);free(g_SecondaryActorFiles);return 0;
}
