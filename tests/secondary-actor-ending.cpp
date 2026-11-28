#include "SecondaryActorEnding.hpp"
#include "SecondaryItemFactory.hpp"
#include "AnimationVmExecutionState.hpp"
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
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryMasterView *g_SecondaryMaster;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1.0f;
RenderVertex g_AnimationQuad[4];

namespace
{
SecondaryItemPoolView *pool;
SceneVmRegistryView *registry;
SecondaryActorConstructionView *actor;
SceneAnimationFileView file,endingFile;
SecondaryActorEndingSettings &Settings()
{
    return *reinterpret_cast<SecondaryActorEndingSettings *>(actor->state.unknown1678);
}
SecondaryDropDistributionView &Drops()
{
    return *reinterpret_cast<SecondaryDropDistributionView *>(&actor->state.effect);
}
void Reset()
{
    memset(pool,0,sizeof(*pool));memset(registry,0,sizeof(*registry));memset(actor,0,sizeof(*actor));
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int i=0;i<12;++i)g_SoundManagerQueue.effects.ids[i]=-1;
    g_TextRandomState.seed=0x5678;g_TextRandomState.calls=0;file.unknown130=endingFile.unknown130=0;
    Settings().sound=Settings().script=-1;
    actor->state.world.position.x=96;actor->state.world.position.y=2;actor->state.world.position.z=3;
    actor->unknown27b4=0xcafebabe;
}
void Cleared()
{
    assert(!Drops().primaryType);
    for(int i=0;i<19;++i)assert(!Drops().counts[i]);
    assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
    assert(actor->unknown27b4==0xcafebabe && !actor->unknown103c);
    assert(actor->state.world.position.x==96 && actor->state.world.position.y==2 && actor->state.world.position.z==3);
}
void Empty()
{
    Reset();unsigned char copy[sizeof(*actor)];memcpy(copy,actor,sizeof(copy));
    assert(EndSecondaryActor(actor)==1);Cleared();
    assert(!memcmp(copy,actor,sizeof(copy)) && g_TextRandomState.calls==2);
    assert(!registry->executedScripts && !pool->ringIssues && g_SoundManagerQueue.effects.ids[0]==-1);
}
void EndingAndDrops()
{
    Reset();Settings().sound=6;Settings().script=1;Settings().fileIndex=1;
    Drops().primaryType=1;Drops().counts[0]=1;Drops().counts[8]=1;Drops().counts[18]=77;
    assert(EndSecondaryActor(actor)==1);Cleared();
    assert(pool->records[0].state==1 && pool->records[1].state==1 && !pool->records[2].state);
    assert(pool->records[0].type==1 && pool->records[1].type==1);
    assert(pool->records[616].state==5 && pool->records[616].type==9 && pool->ringIndex==1 && pool->ringIssues==1);
    assert(pool->records[0].position.x==96 && pool->records[0].position.y==2 && pool->records[0].position.z==3);
    assert(g_TextRandomState.calls==10 && registry->executedScripts==5 && registry->nextId==1);
    assert(endingFile.unknown130==1 && !file.unknown130);
    SceneAnimationVmView *vm=registry->first->vm;assert(registry->first==registry->firstTail);
    assert(vm->layer==4 && vm->scriptId==1 && vm->file==&endingFile && vm->fileId==9);
    assert(vm->offset.x==320 && vm->offset.y==18 && vm->offset.z==3);
    assert(g_SoundManagerQueue.effects.ids[0]==6 && g_SoundManagerQueue.effects.counts[0]==1);
    assert(g_SoundManagerQueue.effects.pans[0][0]==500 && g_SoundManagerQueue.effects.ids[1]==-1);
    assert(Settings().sound==6 && Settings().script==1 && Settings().fileIndex==1);
}
void SpecialDrops()
{
    Reset();Drops().primaryType=10;Drops().counts[15]=1;
    assert(EndSecondaryActor(actor)==1);Cleared();
    assert(pool->records[600].state==6 && pool->records[600].type==10);
    assert(pool->records[601].state==8 && pool->records[601].type==16 && pool->records[601].animationId);
    assert(!pool->records[602].state && pool->specialCursor==1 && g_TextRandomState.calls==6);
    assert(registry->executedScripts==2 && registry->nextId==1 && file.unknown130==1 && !endingFile.unknown130);
    SceneAnimationVmView *vm=registry->first->vm;
    assert(vm->layer==23 && vm->scriptId==16+0xa5 && !vm->offset.x && !vm->offset.y && !vm->offset.z);
    assert(g_SoundManagerQueue.effects.ids[0]==55 && g_SoundManagerQueue.effects.pans[0][0]==500);
}
}
int main()
{
    // Prepared inputs exercise the completed direct lower graph. The actual
    // nonnull44A890/44AF00 controller cycle remains unimplemented/unexecuted;
    // no callback fixture replaces it and no complete ending gate is claimed.
    pool=static_cast<SecondaryItemPoolView *>(calloc(1,sizeof(*pool)));
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    actor=static_cast<SecondaryActorConstructionView *>(calloc(1,sizeof(*actor)));
    g_SecondaryActorFiles=static_cast<SecondaryHostFilesView *>(calloc(1,sizeof(SecondaryHostFilesView)));
    g_SecondaryMaster=static_cast<SecondaryMasterView *>(calloc(1,sizeof(SecondaryMasterView)));
    assert(pool && registry && actor && g_SecondaryActorFiles && g_SecondaryMaster);
    g_SessionRetainedPool=reinterpret_cast<SessionRetainedPoolPrefixView *>(pool);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    memset(&file,0,sizeof(file));memset(&endingFile,0,sizeof(endingFile));file.index=7;endingFile.index=9;
    g_SecondaryActorFiles->file=reinterpret_cast<AnimationFileView *>(&file);
    AnimationFileView **files=&g_SecondaryMaster->actorFile;
    files[0]=reinterpret_cast<AnimationFileView *>(&file);files[1]=reinterpret_cast<AnimationFileView *>(&endingFile);
    AnimationVmInstruction halt={2,sizeof(AnimationVmInstruction),0,0};
    unsigned char *scripts[256];for(int i=0;i<256;++i)scripts[i]=reinterpret_cast<unsigned char *>(&halt);
    file.scripts=endingFile.scripts=scripts;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;Empty();EndingAndDrops();SpecialDrops();
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    free(pool);free(registry);free(actor);free(g_SecondaryActorFiles);free(g_SecondaryMaster);return 0;
}
