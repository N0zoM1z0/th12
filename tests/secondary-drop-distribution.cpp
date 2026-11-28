#include "SecondaryDropDistribution.hpp"
#include "SecondaryDropEmission.hpp"
#include "SecondaryItemFactory.hpp"
#include "SecondaryProgramExtension.hpp"
#include "AnimationVmExecutionState.hpp"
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
void Reset()
{
    memset(pool,0,sizeof(*pool));memset(registry,0,sizeof(*registry));
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int i=0;i<12;++i) g_SoundManagerQueue.effects.ids[i]=-1;
    g_TextRandomState.seed=0x5678;g_TextRandomState.calls=0;file.unknown130=0;
}
void Cleared(const SecondaryDropDistributionView &drops)
{
    for(int i=0;i<19;++i) assert(drops.counts[i]==0);
    assert(g_MainRuntime.criticalDepth[9]==0 && g_MainRuntime.criticalDepth[10]==0);
    assert(g_PrimaryRandomState.calls==0);
}
void NoDrops()
{
    Reset();SecondaryDropDistributionView drops;memset(&drops,0,sizeof(drops));
    drops.primaryType=17;drops.counts[0]=-2;drops.counts[18]=99;drops.width=11;drops.height=7;
    DistributeSecondaryDrops(&drops,0);Cleared(drops);
    assert(drops.primaryType==17 && drops.width==11 && drops.height==7);
    assert(g_TextRandomState.calls==2 && !pool->ringIssues && !registry->executedScripts);
    for(int i=0;i<2664;++i) assert(!pool->records[i].state);
}
void EmissionWrapper()
{
    Reset(); SecondaryDropDistributionView drops; memset(&drops, 0, sizeof(drops));
    drops.primaryType = 9; drops.counts[8] = 1; drops.counts[18] = 88;
    drops.width = 0; drops.height = 0; CameraVector at = {12, 34, 56};
    EmitSecondaryDrops(&drops, &at); Cleared(drops);
    assert(!drops.primaryType && drops.width == 0 && drops.height == 0);
    assert(pool->ringIssues == 2 && pool->ringIndex == 2 && g_TextRandomState.calls == 6);
    const SecondaryItemView &primary = pool->records[616], &distributed = pool->records[617];
    assert(primary.type == 9 && distributed.type == 9);
    assert(primary.position.x == 12 && primary.position.y == 34 && primary.position.z == 56);
    assert(distributed.position.x == 12 && distributed.position.y == 34 && distributed.position.z == 56);
    assert(primary.velocity.y == -2.2f && distributed.velocity.y == -2.2f);
    // Even an empty descriptor still enters the real distributor's initial RNG.
    EmitSecondaryDrops(&drops, 0); Cleared(drops);
    assert(pool->ringIssues == 2 && g_TextRandomState.calls == 8);
    Reset(); memset(&drops, 0, sizeof(drops)); drops.primaryType = 1;
    for (int i = 0; i < 600; ++i) pool->records[i].state = 1;
    EmitSecondaryDrops(&drops, &at); Cleared(drops);
    assert(!drops.primaryType && !registry->executedScripts && g_TextRandomState.calls == 2);
}
void EveryType()
{
    Reset();SecondaryDropDistributionView drops;memset(&drops,0,sizeof(drops));
    drops.primaryType=99;for(int i=0;i<18;++i)drops.counts[i]=1;
    drops.counts[18]=100;CameraVector at={50,60,3};
    DistributeSecondaryDrops(&drops,&at);Cleared(drops);
    assert(drops.primaryType==99 && drops.width==0 && drops.height==0);
    assert(g_TextRandomState.calls==74 && pool->ringIndex==1 && pool->ringIssues==1 && pool->specialCursor==6);
    for(int i=0;i<8;++i)
    {
        const SecondaryItemView &item=pool->records[i];assert(item.type==i+1 && item.state==1);
        assert(item.position.x==50 && item.position.y==60 && item.position.z==3);
        assert(item.primaryVm.scriptId==i+1+0xa5 && item.secondaryVm.scriptId==i+1+0xb9);
        assert(fabs(item.velocity.x)<0.000001 && item.velocity.y==-2.2f);
    }
    for(int i=0;i<9;++i)
    {
        const SecondaryItemView &item=pool->records[600+i];assert(item.type==10+i && item.state==(i<6?6:8));
        assert(item.position.x==50 && item.position.y==60 && item.position.z==3);
        if(i>=6)assert(item.animationId);
    }
    assert(pool->records[616].state==5 && pool->records[616].type==9);
    assert(!pool->records[8].state && !pool->records[609].state && !pool->records[617].state);
    assert(registry->executedScripts==29 && registry->nextId==7 && file.unknown130==7);
    assert(g_SoundManagerQueue.effects.ids[0]==50 && g_SoundManagerQueue.effects.counts[0]==4);
    assert(g_SoundManagerQueue.effects.ids[1]==55 && g_SoundManagerQueue.effects.counts[1]==6);
    int published=0;for(SceneVmNodeView *n=registry->first;n;n=n->next)++published;assert(published==7);
}
void GeometryAndConsumption()
{
    Reset();SecondaryDropDistributionView drops;memset(&drops,0,sizeof(drops));
    drops.counts[0]=2;drops.counts[8]=2;drops.width=11;drops.height=7;
    CameraVector at={3,4,-0.0f};
    DistributeSecondaryDrops(&drops,&at);Cleared(drops);
    // Numeric examples derived from the target's reviewed RNG/rounding order.
    // Tolerance allows the distinct maintained FCOS/FSIN math frontier.
    // Next32 joins the unrotated intermediates; Next16 returns rotated state.
    const float xy[4][2]={{8.269209862f,-0.305491447f},{10.201745987f,4.278131485f},
                          {7.745565414f,9.266990662f},{-2.635106087f,9.946147919f}};
    const int indices[]={0,1,616,617};
    for(int i=0;i<4;++i)
    {
        const SecondaryItemView &item=pool->records[indices[i]];
        assert(fabs(item.position.x-xy[i][0])<0.000003 && fabs(item.position.y-xy[i][1])<0.000003);
        unsigned int bits;memcpy(&bits,&item.position.z,4);assert(bits==0);
    }
    assert(g_TextRandomState.calls==18 && g_TextRandomState.seed==0xe4ca);
    assert(pool->ringIssues==2 && pool->ringIndex==2 && registry->executedScripts==4);
    assert(drops.width==11 && drops.height==7 && at.x==3 && at.y==4);
    // Even when ordinary capacity is exhausted, each requested drop consumes
    // its radius/update RNG pair and the final descriptor clear still runs.
    Reset();for(int i=0;i<600;++i)pool->records[i].state=1;
    memset(&drops,0,sizeof(drops));drops.counts[0]=2;
    DistributeSecondaryDrops(&drops,&at);Cleared(drops);
    assert(g_TextRandomState.calls==10 && !registry->executedScripts && !pool->records[600].state);
}
}
int main()
{
    // Prepared pool/renderer inputs; actual owned providers execute below.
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
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;NoDrops();EmissionWrapper();EveryType();GeometryAndConsumption();
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    free(pool);free(registry);free(g_SecondaryActorFiles);return 0;
}
