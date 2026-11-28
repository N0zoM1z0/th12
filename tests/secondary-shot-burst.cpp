#include "SecondaryShotBurst.hpp"
#include "SecondaryDamageAreas.hpp"
#include "AnimationVmExecutionState.hpp"
#include "StageSceneObjects.hpp"
#include "MainRuntime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AngleMath.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1.0f;
RenderVertex g_AnimationQuad[4];

namespace
{
const unsigned int ownerBytes=0xc440+16;
unsigned char *buffer,*before;
SecondaryShotOwnerView *owner;
SceneVmRegistryView *registry;
SceneAnimationFileView file;
AnimationVmInstruction halt={2,8,0,0};
unsigned char *scripts[256];

unsigned int Bits(float value)
{
    unsigned int result;memcpy(&result,&value,4);return result;
}
void Near(float actual,float expected)
{
    assert(fabs(actual-expected)<0.0001f);
}
void InitialDescriptor()
{
    const SecondaryShotDescriptor &d=g_SecondaryBurstShotDescriptor;
    assert(d.interval==30 && !d.unknown001 && d.damage==2 && !d.offsetX && !d.offsetY);
    assert(d.width==24 && d.height==24 && !d.angle && d.speed==3 && !d.emitter && d.type==4);
    assert(d.script==8 && d.hitScript==9 && d.sound==40 && !d.create && !d.otherCallback && !d.hit);
    assert(d.update==UpdateSecondaryBurstShot);
}
void Reset(int available,unsigned short seed)
{
    memset(buffer,0xa5,ownerBytes);memset(registry,0,sizeof(*registry));
    owner->file=&file;
    for(int i=0;i<256;++i)owner->records[i].state=1;
    for(int j=0;j<available;++j)
    {
        SecondaryShotView &shot=owner->records[j];shot.state=0;
        shot.time.flags=0x80;shot.motion.flags=0x80;
        shot.motion.radius=7;shot.motion.radialVelocity=2;
        shot.trackedActor=reinterpret_cast<SecondaryActorConstructionView *>(0x1234);
        shot.trackedSerial=777;shot.hit=111;shot.signaled=222;shot.unknown070=0x12345678;
    }
    SecondaryShotView &original=owner->records[50];
    original.motion.position.x=1.5f;original.motion.position.y=-2.5f;original.motion.position.z=-0.0f;
    SecondaryDamageAreasView *areas=reinterpret_cast<SecondaryDamageAreasView *>(buffer);
    for(int k=0;k<128;++k)areas->records[k].flags=0;
    memcpy(before,buffer,ownerBytes);
    g_TextRandomState.seed=seed;g_TextRandomState.calls=0;
    file.index=7;file.unknown130=0;file.busy=0;file.scripts=scripts;
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int n=0;n<12;++n)g_SoundManagerQueue.effects.ids[n]=-1;
    // A previous publication is real mutable input, even when every slot is full.
    g_SecondaryBurstShotDescriptor.angle=999;
}
void Example(int available,unsigned short seed,bool cycle)
{
    Reset(available,seed);
    RandomStateView expectedRandom=g_TextRandomState;
    unsigned int word=RandomNext32(&expectedRandom);
    float signedUnit=static_cast<float>(static_cast<double>(word)*(1.0/2147483648.0)-1.0);
    float angle=NormalizeAngle(static_cast<float>(signedUnit*static_cast<double>(3.1415927410125732f)));
    float angles[6];
    for(int i=0;i<6;++i)
    {
        angles[i]=angle;
        angle=NormalizeAngle(static_cast<float>(angle+static_cast<double>(1.0471975803375244f)));
    }
    SecondaryShotDescriptor expectedDescriptor=g_SecondaryBurstShotDescriptor;
    expectedDescriptor.angle=angles[5];
    SecondaryShotHitCallback hit=EmitSecondaryShotHitBurst;
    CameraVector target={-999,-888,-777},oldTarget=target;
    assert(hit(NULL,&owner->records[50],&target)==0);
    assert(!memcmp(&target,&oldTarget,sizeof(target)));
    assert(!memcmp(&g_SecondaryBurstShotDescriptor,&expectedDescriptor,sizeof(expectedDescriptor)));
    assert(g_TextRandomState.seed==expectedRandom.seed && g_TextRandomState.calls==2);
    assert(!g_PrimaryRandomState.calls);
    assert(file.unknown130==available && registry->nextId==static_cast<unsigned int>(available));
    assert(registry->executedScripts==static_cast<unsigned int>(available));
    SceneVmNodeView *node=registry->first;
    for(int created=0;created<available;++created,node=node->next)
    {
        SecondaryShotView &shot=owner->records[created];assert(node);
        SceneAnimationVmView *vm=node->vm;
        const double radians=angles[created];
        float offsetX=static_cast<float>(cos(radians)*12.0),offsetY=static_cast<float>(sin(radians)*12.0);
        float vx=static_cast<float>(cos(radians)*3.0),vy=static_cast<float>(sin(radians)*3.0);
        float burstX=1.5f+offsetX,burstY=-2.5f+offsetY;
        Near(shot.motion.position.x,static_cast<float>(static_cast<double>(burstX)-vx));
        Near(shot.motion.position.y,static_cast<float>(static_cast<double>(burstY)-vy));
        assert(Bits(shot.motion.position.z)==0); // native -0 plus +0, not a Z copy
        Near(shot.motion.velocity.x,vx);Near(shot.motion.velocity.y,vy);
        assert(shot.state==1 && shot.damage==2 && shot.width==24 && shot.height==24);
        assert(shot.motion.angle==angles[created] && shot.motion.speed==3 && shot.motion.flags==0x80);
        assert(shot.motion.radius==7 && shot.motion.radialVelocity==2);
        assert(shot.descriptor==&g_SecondaryBurstShotDescriptor && shot.unknown070==0x12345678);
        assert(shot.trackedActor==reinterpret_cast<SecondaryActorConstructionView *>(0x1234));
        assert(shot.trackedSerial==777 && shot.hit==111 && shot.signaled==222);
        assert(shot.time.flags==0x81 && shot.time.previous==-1 && !shot.time.current && !shot.time.fraction);
        assert(shot.time.scale==&g_AnimationTimeScale && !shot.auxiliaryAnimationId);
        assert(shot.animationId==static_cast<unsigned int>(created+1));
        assert(vm->id==shot.animationId && vm->scriptId==13 && vm->layer==23 && vm->file==&file);
        Near(vm->offset.x,static_cast<float>(shot.motion.position.x+224.0));
        Near(vm->offset.y,static_cast<float>(shot.motion.position.y+16.0));
        assert(Bits(vm->offset.z)==0);
        assert(g_SoundManagerQueue.effects.pans[0][created]==
            static_cast<int>(shot.motion.position.x*1000.0/192.0));
    }
    assert(!node);
    assert(g_SoundManagerQueue.effects.ids[0]==(available?40:-1));
    assert(g_SoundManagerQueue.effects.counts[0]==available);
    const unsigned int start=0xa58,end=start+available*sizeof(SecondaryShotView);
    assert(!memcmp(before,buffer,start) && !memcmp(before+end,buffer+end,ownerBytes-end));
    if(cycle)
    {
        SecondaryShotView &shot=owner->records[0];
        SecondaryDamageAreasView *areas=reinterpret_cast<SecondaryDamageAreasView *>(buffer);
        assert(shot.descriptor->update==UpdateSecondaryBurstShot);
        for(int tick=0;tick<31;++tick)
        {
            assert(shot.descriptor->update(g_SecondaryActorReferences,&shot)==0);
            assert(shot.state==1 && !areas->records[0].flags);
        }
        assert(shot.motion.speed<0);
        assert(shot.descriptor->update(g_SecondaryActorReferences,&shot)==0 && shot.state==2);
        assert(registry->first->vm->event==2);
        const SecondaryDamageAreaView &area=areas->records[0];
        assert(area.flags==3 && area.radius==12 && area.scalar==1.4f);
        assert(area.damage==4 && area.period==4 && area.time.current==15 && area.time.previous==14);
        assert(!memcmp(&area.motion.position,&shot.motion.position,sizeof(CameraVector)));
        assert(shot.descriptor->update(g_SecondaryActorReferences,&shot)==0 && !areas->records[1].flags);
    }
    assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
}
}
int main()
{
    InitialDescriptor();
    buffer=static_cast<unsigned char *>(malloc(ownerBytes));before=static_cast<unsigned char *>(malloc(ownerBytes));
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    assert(buffer && before && registry);owner=reinterpret_cast<SecondaryShotOwnerView *>(buffer);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(buffer);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    for(int i=0;i<256;++i)scripts[i]=reinterpret_cast<unsigned char *>(&halt);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;
        Example(6,0x5678,true);Example(3,0x8000,false);Example(0,0x5678,false);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(registry);free(before);free(buffer);return 0;
}
