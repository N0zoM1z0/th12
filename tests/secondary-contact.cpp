#include "SecondaryContact.hpp"
#include "AnimationVmExecutionState.hpp"
#include "SessionLowerCleanup.hpp"
#include "StageSceneObjects.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
StageDistortionGateView *g_StageDistortionGate;
void *g_SessionOwner43c4;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1.0f;
RenderVertex g_AnimationQuad[4];

namespace
{
SceneVmRegistryView *registry;
SecondaryContactOwnerView *owner;
SessionVmOwner43c4View *session;
SceneAnimationFileView file,embeddedFile;
SceneAnimationVmView oldVm;
SecondaryDialogueSessionView dialogue;
SecondaryContactDistortionView gate;
SecondaryContactConfigView config={0,3};
float retainedScale=0.5f;
AnimationVmInstruction halt={2,sizeof(AnimationVmInstruction),0,0};
unsigned char *scripts[81];
void Filled(const unsigned char *bytes,unsigned int count)
{
    for(unsigned int i=0;i<count;++i)assert(bytes[i]==0xa5);
}
void Reset(bool initialized,bool duplicate,unsigned int flags,int age,int selection,int dialogueMode)
{
    memset(registry,0,sizeof(*registry));memset(owner,0,sizeof(*owner));memset(session,0,sizeof(*session));
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int i=0;i<12;++i)g_SoundManagerQueue.effects.ids[i]=-1;
    memset(owner->unknown000,0xa5,sizeof(owner->unknown000));
    memset(owner->unknown4c8,0xa5,sizeof(owner->unknown4c8));
    memset(owner->unknown988,0xa5,sizeof(owner->unknown988));
    memset(owner->unknowna44,0xa5,sizeof(owner->unknowna44));
    owner->file=&embeddedFile;owner->state=1;owner->config=&config;
    owner->position.x=1.5f;owner->position.y=2.5f;owner->position.z=3.5f;owner->flags=0xa5123454;
    owner->vm.offset.x=41;owner->vm.offset.y=42;owner->vm.offset.z=43;owner->vm.layer=7;
    owner->contactTime.flags=0x80|initialized;owner->contactTime.scale=&retainedScale;
    owner->contactTime.current=3;owner->contactTime.previous=2;owner->contactTime.fraction=3;
    owner->graceTime.flags=0x40|initialized;owner->graceTime.scale=&retainedScale;
    owner->graceTime.current=12;owner->graceTime.previous=11;owner->graceTime.fraction=12;
    file.unknown130=embeddedFile.unknown130=0;
    memset(&gate,0xa5,sizeof(gate));gate.flags=flags;gate.elapsedFrames=age;gate.unknown080=123;
    session->selectionGate=selection;g_SessionOwner43c4=session;
    memset(&dialogue,0,sizeof(dialogue));g_SecondaryDialogueSession=dialogueMode<0?0:&dialogue;
    reinterpret_cast<SecondaryContactDialogueView *>(&dialogue)->flags=dialogueMode==1?0x200:0;
    memset(&oldVm,0,sizeof(oldVm));
    if(duplicate)
    {
        oldVm.id=1;oldVm.offset.x=oldVm.offset.y=oldVm.offset.z=-99;
        oldVm.updateNode.vm=&oldVm;registry->first=registry->firstTail=&oldVm.updateNode;
    }
}
void Check(bool initialized,bool duplicate,unsigned int expectedFlags,int expected080,bool sound)
{
    assert(owner->state==4 && owner->config==&config && owner->flags==0xa5123454);
    assert(owner->position.x==1.5f && owner->position.y==2.5f && owner->position.z==3.5f);
    Filled(owner->unknown000,sizeof(owner->unknown000));Filled(owner->unknown4c8,sizeof(owner->unknown4c8));
    Filled(owner->unknown988,sizeof(owner->unknown988));Filled(owner->unknowna44,sizeof(owner->unknowna44));
    assert(owner->contactTime.flags==0x81 && owner->contactTime.previous==-1 && !owner->contactTime.current && owner->contactTime.fraction==0);
    assert(owner->graceTime.flags==0x41 && owner->graceTime.previous==5 && owner->graceTime.current==6 && owner->graceTime.fraction==6);
    assert(owner->contactTime.scale==(initialized?&retainedScale:&g_AnimationTimeScale));
    assert(owner->graceTime.scale==(initialized?&retainedScale:&g_AnimationTimeScale));
    assert(owner->vm.file==&embeddedFile && owner->vm.fileId==9 && owner->vm.scriptId==0);
    assert(owner->vm.offset.x==41 && owner->vm.offset.y==42 && owner->vm.offset.z==43 && owner->vm.layer==7);
    assert(file.unknown130==33 && !embeddedFile.unknown130 && registry->executedScripts==34 && registry->nextId==33);
    int count=0;
    for(SceneVmNodeView *n=registry->first;n;n=n->next,++count)
    {
        SceneAnimationVmView *vm=n->vm;
        if(duplicate && count==0)
        {
            assert(vm==&oldVm && vm->offset.x==225.5f && vm->offset.y==18.5f && vm->offset.z==3.5f);continue;
        }
        int created=count-(duplicate?1:0);assert(vm->id==static_cast<unsigned int>(created+1));
        assert(vm->file==&file && vm->scriptId==(created?80:79) && vm->layer==0);
        if(duplicate && created==0)assert(!vm->offset.x && !vm->offset.y && !vm->offset.z);
        else assert(vm->offset.x==225.5f && vm->offset.y==18.5f && vm->offset.z==3.5f);
    }
    assert(count==(duplicate?34:33));
    assert(g_SoundManagerQueue.effects.ids[0]==(sound?2:-1));
    if(sound)assert(g_SoundManagerQueue.effects.counts[0]==1 && !g_SoundManagerQueue.effects.pans[0][0]);
    assert(gate.flags==expectedFlags && gate.unknown080==expected080);
    assert(!g_MainRuntime.criticalDepth[9] && !g_PrimaryRandomState.calls && !g_TextRandomState.calls);
}
}
int main()
{
    // Actual providers over prepared physical inputs; no player/reference
    // bootstrap, original-game runtime or complete state/creator is claimed.
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    owner=static_cast<SecondaryContactOwnerView *>(calloc(1,sizeof(*owner)));
    session=static_cast<SessionVmOwner43c4View *>(calloc(1,sizeof(*session)));
    g_SecondaryActorFiles=static_cast<SecondaryHostFilesView *>(calloc(1,sizeof(SecondaryHostFilesView)));
    assert(registry && owner && session && g_SecondaryActorFiles);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(owner);
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    memset(&file,0,sizeof(file));memset(&embeddedFile,0,sizeof(embeddedFile));file.index=7;embeddedFile.index=9;
    scripts[0]=scripts[79]=scripts[80]=reinterpret_cast<unsigned char *>(&halt);file.scripts=embeddedFile.scripts=scripts;
    g_SecondaryActorFiles->file=reinterpret_cast<AnimationFileView *>(&file);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    const struct { unsigned int flags; int age,selection,dialogue; unsigned int outFlags; int out080; } cases[]={
        {0xcafe00a4,60,1,-1,0xcafe00a4,123},
        {0xcafe0001,59,1,0,0xcafe0021,123},
        {0xcafe0001,59,0,1,0xcafe0001,123},
        {0xcafe0021,59,0,0,0xcafe0021,123},
        {0xcafe0023,60,1,-1,0xcafe0001,0},
    };
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;
        for(unsigned int i=0;i<sizeof(cases)/sizeof(cases[0]);++i)
        {
            bool initialized=(i&1)!=0,duplicate=i==3;
            Reset(initialized,duplicate,cases[i].flags,cases[i].age,cases[i].selection,cases[i].dialogue);
            if(cases[i].age>=60)g_SessionOwner43c4=0; // Not read on this native branch.
            EnterSecondaryContactState(g_SecondaryActorReferences);
            Check(initialized,duplicate,cases[i].outFlags,cases[i].out080,cases[i].dialogue==0);
        }
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(registry);free(owner);free(session);free(g_SecondaryActorFiles);return 0;
}
