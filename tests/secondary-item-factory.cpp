#include "SecondaryItemFactory.hpp"
#include "SecondaryProgramExtension.hpp"
#include "AnimationVmExecutionState.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "Random.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
SecondaryHostFilesView *g_SecondaryActorFiles;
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
SceneAnimationFileView file;
float retainedScale=0.5f;
void SoundReset()
{
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int i=0;i<12;++i) g_SoundManagerQueue.effects.ids[i]=-1;
}
void Timer(const SceneVmTimer &time,float *scale)
{
    assert(time.previous==-1 && !time.current && time.fraction==0 && (time.flags&1) && time.scale==scale);
}
void Ordinary(int type)
{
    SecondaryItemView &item=pool->records[0];memset(&item,0xa5,sizeof(item));item.state=0;
    item.firstTime.flags=0x80;
    unsigned char second[sizeof(item.secondTime)];memcpy(second,&item.secondTime,sizeof(second));
    CameraVector at={-500,2,3};unsigned int before=registry->executedScripts;
    assert(CreateSecondaryItem(type,&at,0,2)==&item);
    assert(item.state==1 && item.type==type && !item.animationId && !item.unknown9b8 && !item.unknown9bc);
    assert(item.position.x==-192 && item.position.y==2 && item.position.z==3 && at.x==-500);
    assert(item.velocity.x==2 && item.velocity.y==0 && item.velocityZ==0 && item.unknown984==0);
    Timer(item.firstTime,&g_AnimationTimeScale);assert(item.firstTime.flags==0x81);
    assert(!memcmp(second,&item.secondTime,sizeof(second)) && item.variant==static_cast<int>(0xa5a5a5a5u));
    assert(item.primaryVm.scriptId==type+0xa5 && item.secondaryVm.scriptId==type+0xb9);
    assert(item.primaryVm.file==&file && item.secondaryVm.file==&file && item.primaryVm.color==0xffffffffu);
    assert(!item.primaryVm.instruction && !item.secondaryVm.instruction);
    unsigned int extra=type>=4 && type<=7;
    assert(registry->executedScripts==before+2+extra);
    if(extra)
    {
        SceneAnimationVmView *vm=registry->firstTail->vm;
        assert(vm->layer==23 && vm->scriptId==100 && vm->offset.x==32 && vm->offset.y==18 && vm->offset.z==3);
        assert(g_SoundManagerQueue.effects.ids[0]==50);
    }
    assert(g_MainRuntime.criticalDepth[9]==0);
    item.state=0;
}
void Special(int type)
{
    SecondaryItemView &item=pool->records[600];memset(&item,0xa5,sizeof(item));item.state=0;
    item.firstTime.flags=0x81;item.firstTime.scale=&retainedScale;
    item.secondTime.flags=0x80;
    CameraVector at={500,-2,3};unsigned int before=registry->executedScripts;
    unsigned int cursor=pool->specialCursor;
    unsigned char secondVm[sizeof(item.secondaryVm)];memcpy(secondVm,&item.secondaryVm,sizeof(secondVm));
    unsigned char secondTime[sizeof(item.secondTime)];memcpy(secondTime,&item.secondTime,sizeof(secondTime));
    unsigned char primary[sizeof(item.primaryVm)];memcpy(primary,&item.primaryVm,sizeof(primary));
    assert(CreateSecondaryItem(type,&at,0,99)==&item);
    assert(item.type==type && !item.unknown9b8 && item.position.x==192 && item.position.z==3);
    assert(item.velocityZ==0 && item.unknown984==0 && !memcmp(secondVm,&item.secondaryVm,sizeof(secondVm)));
    Timer(item.firstTime,&retainedScale);assert(item.firstTime.flags==0x81);
    assert(registry->executedScripts==before+1 && g_MainRuntime.criticalDepth[9]==0);
    if(type<16)
    {
        assert(item.state==6 && item.position.y==-2 && !item.animationId && !item.unknown9c4);
        Timer(item.secondTime,&g_AnimationTimeScale);
        assert(pool->specialCursor==cursor+1 && item.primaryVm.scriptId==type+0xa5);
        assert(fabs(item.velocity.x-((pool->specialCursor&1)?-1.06066017f:1.06066017f))<0.000001);
        assert(fabs(item.velocity.y-1.06066017f)<0.000001);
        assert(g_SoundManagerQueue.effects.ids[0]==55 && g_SoundManagerQueue.effects.pans[0][0]==2604);
    }
    else
    {
        assert(item.state==8 && item.position.y==0 && item.velocity.x==0 && item.velocity.y==0);
        assert(pool->specialCursor==cursor && !memcmp(secondTime,&item.secondTime,sizeof(secondTime)));
        reinterpret_cast<SceneAnimationVmView *>(primary)->color=0xffffffffu;
        assert(!memcmp(primary,&item.primaryVm,sizeof(primary)));
        SceneAnimationVmView *vm=registry->firstTail->vm;
        assert(item.animationId==vm->id && vm->id && vm->layer==23 && vm->scriptId==type+0xa5);
        assert(!vm->offset.x && !vm->offset.y && !vm->offset.z);
    }
    assert(item.unknown9bc==static_cast<int>(0xa5a5a5a5u));item.state=0;
}
void Ring()
{
    const int issues[]={0,254,255,510,511,1022,1023};
    const int variants[]={3,3,11,11,23,23,47};
    CameraVector at={500,-2,3};
    for(unsigned int i=0;i<sizeof(issues)/sizeof(issues[0]);++i)
    {
        pool->ringIndex=2047;pool->ringIssues=issues[i];
        SecondaryItemView &item=pool->records[2663];memset(&item,0xa5,sizeof(item));item.state=0;
        item.firstTime.flags=0;
        unsigned char firstVm[sizeof(item.primaryVm)];memcpy(firstVm,&item.primaryVm,sizeof(firstVm));
        assert(CreateSecondaryItem(9,&at,0,3)==&item);
        assert(item.state==5 && item.type==9 && item.unknown9b8==9 && item.variant==variants[i]);
        assert(item.position.x==500 && item.velocity.x==3 && item.velocity.y==0 && !item.animationId);
        Timer(item.firstTime,&g_AnimationTimeScale);
        assert(pool->ringIndex==0 && pool->ringIssues==issues[i]+1 && !memcmp(firstVm,&item.primaryVm,sizeof(firstVm)));
        assert(item.unknown9bc==static_cast<int>(0xa5a5a5a5u));
    }
    // A busy ring slot is returned untouched; issue and cursor still advance.
    pool->ringIndex=2047;unsigned char copy[sizeof(SecondaryItemView)];
    memcpy(copy,&pool->records[2663],sizeof(copy));int before=pool->ringIssues;
    assert(CreateSecondaryItem(9,0,0,0)==&pool->records[2663]);
    assert(!memcmp(copy,&pool->records[2663],sizeof(copy)) && pool->ringIndex==0 && pool->ringIssues==before+1);
}
void CapacityAndBounds()
{
    CameraVector at={96,2,3};
    for(int i=0;i<616;++i) pool->records[i].state=1;
    unsigned char *copy=static_cast<unsigned char *>(malloc(sizeof(pool->records)));
    assert(copy);memcpy(copy,pool->records,sizeof(pool->records));
    assert(CreateSecondaryItem(1,0,0,0)==&pool->records[600]);
    assert(CreateSecondaryItem(18,0,0,0)==&pool->records[616]);
    unsigned int cursor=pool->specialCursor;SoundReset();
    assert(CreateSecondaryItem(10,&at,0,0)==&pool->records[616]);
    assert(pool->specialCursor==cursor+1 && g_SoundManagerQueue.effects.ids[0]==55 && g_SoundManagerQueue.effects.pans[0][0]==500);
    assert(!memcmp(copy,pool->records,sizeof(pool->records)));free(copy);
    // Search must reach the final available member of each linear group.
    pool->records[599].state=0;assert(CreateSecondaryItem(1,&at,0,1)==&pool->records[599]);
    pool->records[615].state=0;assert(CreateSecondaryItem(18,&at,0,1)==&pool->records[615]);
    pool->records[0].state=0;
    unsigned int nanBits=0x7fc00000;memcpy(&at.x,&nanBits,4);
    assert(CreateSecondaryItem(1,&at,0,1)==&pool->records[0]);
    assert(_isnan(pool->records[0].position.x));
    pool->records[600].state=0;at.x=0;memcpy(&at.y,&nanBits,4);
    assert(CreateSecondaryItem(16,&at,0,1)==&pool->records[600]);
    assert(_isnan(pool->records[600].position.y));
    pool->records[600].state=0;at.y=-0.0f;
    CreateSecondaryItem(16,&at,0,1);unsigned int bits;memcpy(&bits,&pool->records[600].position.y,4);assert(bits==0);
}
}
int main()
{
    // Prepared retained-pool/renderer inputs, not a replacement pool bootstrap.
    pool=static_cast<SecondaryItemPoolView *>(calloc(1,sizeof(*pool)));
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    g_SecondaryActorFiles=static_cast<SecondaryHostFilesView *>(calloc(1,sizeof(SecondaryHostFilesView)));
    assert(pool && registry && g_SecondaryActorFiles);
    g_SessionRetainedPool=reinterpret_cast<SessionRetainedPoolPrefixView *>(pool);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    memset(&file,0,sizeof(file));file.index=7;
    g_SecondaryActorFiles->file=reinterpret_cast<AnimationFileView *>(&file);
    AnimationVmInstruction halt={2,sizeof(AnimationVmInstruction),0,0};
    unsigned char *scripts[256];for(int i=0;i<256;++i)scripts[i]=reinterpret_cast<unsigned char *>(&halt);file.scripts=scripts;
    g_SoundEffectEnqueueDescriptors[50].enqueueValue=71;g_SoundEffectEnqueueDescriptors[55].enqueueValue=73;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;memset(pool,0,sizeof(*pool));
        const int ordinary[]={-1,0,1,2,3,4,5,6,7,8,19};
        for(unsigned int i=0;i<sizeof(ordinary)/sizeof(ordinary[0]);++i){SoundReset();Ordinary(ordinary[i]);}
        for(int type=10;type<=18;++type){SoundReset();Special(type);}
        Ring();CapacityAndBounds();
    }
    assert(g_MainRuntime.criticalDepth[9]==0);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(pool);free(registry);free(g_SecondaryActorFiles);return 0;
}
