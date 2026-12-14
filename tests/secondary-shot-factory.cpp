#include "SecondaryShotFactory.hpp"
#include "AnimationVmExecutionState.hpp"
#include "StageSceneObjects.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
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
unsigned char *buffer,*snapshot;
SecondaryShotOwnerView *owner;
SceneVmRegistryView *registry;
SceneAnimationFileView file;
SceneAnimationVmView oldVm;
float retainedScale=0.5f;
AnimationVmInstruction halt={2,8,0,0};
struct FlagProgram { AnimationVmInstruction set;AnimationVmOperand enabled;AnimationVmInstruction halt; };
FlagProgram rotationProgram={{82,12,0,0},{1},{2,8,0,0}};
unsigned char *scripts[256];

void Near(float actual,float expected)
{
    assert(fabs(actual-expected)<0.0001f);
}
void Reset(int freeIndex,bool initialized,bool radial,bool duplicate,bool rotation,bool busy)
{
    memset(registry,0,sizeof(*registry));memset(buffer,0xa5,ownerBytes);
    owner->file=&file;
    for(int i=0;i<256;++i) owner->records[i].state=1;
    SecondaryShotView &shot=owner->records[freeIndex];shot.state=0;
    shot.time.flags=0x80|initialized;shot.time.scale=&retainedScale;
    shot.time.previous=98;shot.time.current=99;shot.time.fraction=99;
    shot.motion.flags=0x80|radial;shot.motion.velocity.x=2;shot.motion.velocity.y=-3;shot.motion.velocity.z=4;
    shot.motion.radius=7;shot.motion.radialVelocity=2;
    shot.hit=111;shot.signaled=222;shot.unknown070=0x12345678;
    shot.trackedActor=reinterpret_cast<SecondaryActorConstructionView *>(0x1234);shot.trackedSerial=999;
    SecondaryShotEmitterView &emitter=SecondaryShotEmitter(g_SecondaryActorReferences,1);
    emitter.x=1280;emitter.y=-2560;emitter.angle=0.75f;
    SecondaryShotBeamActive(g_SecondaryActorReferences,0)=0;
    SecondaryShotBeamActive(g_SecondaryActorReferences,1)=0;
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int j=0;j<12;++j)g_SoundManagerQueue.effects.ids[j]=-1;
    g_TextRandomState.seed=freeIndex==255?0x8000:0x5678;g_TextRandomState.calls=0;
    file.index=7;file.unknown130=0;file.busy=busy;
    for(int k=0;k<256;++k)scripts[k]=reinterpret_cast<unsigned char *>(&halt);
    scripts[7]=reinterpret_cast<unsigned char *>(rotation?&rotationProgram.set:&halt);
    file.scripts=scripts;
    memset(&oldVm,0,sizeof(oldVm));
    if(duplicate)
    {
        oldVm.id=1;oldVm.flags.value=rotation?0x20000000u:0;
        oldVm.offset.x=oldVm.offset.y=oldVm.offset.z=-99;
        oldVm.updateNode.vm=&oldVm;registry->first=registry->firstTail=&oldVm.updateNode;
    }
}
void Example(int freeIndex,int emitter,int type,float angle,bool initialized,
    bool radial,bool callback,bool duplicate,bool rotation,bool busy,int sound)
{
    Reset(freeIndex,initialized,radial,duplicate,rotation,busy);
    SecondaryShotDescriptor descriptor={0};
    descriptor.damage=-2;descriptor.offsetX=1.25f;descriptor.offsetY=-2.25f;
    descriptor.width=24;descriptor.height=-8;descriptor.angle=angle;descriptor.speed=3;
    descriptor.emitter=static_cast<signed char>(emitter);descriptor.type=static_cast<unsigned char>(type);
    descriptor.script=2;descriptor.sound=static_cast<short>(sound);
    descriptor.create=callback?InitializeSecondaryShotTracking:NULL;
    SecondaryShotDescriptor oldDescriptor=descriptor;
    CameraVector position={1.5f,2.5f,3.5f},oldPosition=position;
    float expectedAngle=angle,expectedSpeed=3;
    RandomStateView expectedRandom=g_TextRandomState;
    if(emitter && angle>=1000)
    {
        float signedUnit=static_cast<float>(static_cast<double>(RandomNext32(&expectedRandom))*(1.0/2147483648.0)-1.0);
        expectedAngle=static_cast<float>(0.75+signedUnit*static_cast<double>(3.1415927410125732f)/12.0);
        signedUnit=static_cast<float>(static_cast<double>(RandomNext32(&expectedRandom))*(1.0/2147483648.0)-1.0);
        expectedSpeed=static_cast<float>(signedUnit+signedUnit+3.0f);
    }
    else if(emitter && angle>=995)expectedAngle=0.75f;
    expectedAngle=NormalizeAngle(NormalizeAngle(expectedAngle));
    float vx=2,vy=-3;
    if(radial)expectedAngle=NormalizeAngle(NormalizeAngle(expectedSpeed+expectedAngle));
    else {vx=static_cast<float>(cos(static_cast<double>(expectedAngle))*expectedSpeed);
          vy=static_cast<float>(sin(static_cast<double>(expectedAngle))*expectedSpeed);}
    float expectedX=static_cast<float>((emitter?10.0:1.5)+1.25-vx);
    float expectedY=static_cast<float>((emitter?-20.0:2.5)-2.25-vy);
    memcpy(snapshot,buffer,ownerBytes);
    assert(CreateSecondaryShot(g_SecondaryActorReferences,&position,&descriptor,17)==0);
    SecondaryShotView &shot=owner->records[freeIndex];
    assert(shot.state==1 && shot.descriptor==&descriptor && shot.damage==-2);
    assert(shot.width==24 && shot.height==-8 && shot.hit==111 && shot.signaled==222);
    assert(shot.unknown070==0x12345678 && shot.motion.flags==(0x80u|radial));
    assert(shot.time.flags==(0x80u|1) && shot.time.previous==-1 && !shot.time.current && !shot.time.fraction);
    assert(shot.time.scale==(initialized?&retainedScale:&g_AnimationTimeScale));
    assert(shot.trackedActor==(callback?NULL:reinterpret_cast<SecondaryActorConstructionView *>(0x1234)));
    assert(shot.trackedSerial==(callback?0:999));
    Near(shot.motion.angle,expectedAngle);Near(shot.motion.speed,expectedSpeed);
    Near(shot.motion.velocity.x,vx);Near(shot.motion.velocity.y,vy);
    assert(shot.motion.velocity.z==(radial?4:0) && shot.motion.radius==(radial?9:7));
    Near(shot.motion.position.x,expectedX);Near(shot.motion.position.y,expectedY);
    assert(shot.motion.position.z==(emitter?0:3.5f));
    assert(g_TextRandomState.seed==expectedRandom.seed && g_TextRandomState.calls==expectedRandom.calls);
    assert(!g_PrimaryRandomState.calls && !memcmp(&descriptor,&oldDescriptor,sizeof(descriptor)));
    assert(!memcmp(&position,&oldPosition,sizeof(position)));
    assert(shot.animationId==1 && shot.auxiliaryAnimationId==(type==2?2u:0u));
    assert(file.unknown130==(type==2?2:1) && registry->nextId==(type==2?2u:1u));
    assert(registry->executedScripts==(busy?0u:(type==2?2u:1u)));
    SceneAnimationVmView *vm=duplicate?&oldVm:registry->first->vm;
    Near(vm->offset.x,static_cast<float>(expectedX+224.0));
    Near(vm->offset.y,static_cast<float>(expectedY+16.0));
    assert(vm->offset.z==shot.motion.position.z);
    if(rotation && (duplicate || !busy))
        assert((vm->flags.value&0x20000004u)==0x20000004u && vm->rotation.z==angle);
    if(duplicate)
    {
        SceneAnimationVmView *allocated=registry->first->next->vm;
        assert(!allocated->offset.x && !allocated->offset.y && !allocated->offset.z);
    }
    if(!busy && !duplicate)assert(vm->scriptId==7 && vm->layer==23 && vm->file==&file);
    if(type==2)
    {
        SceneAnimationVmView *aux=registry->firstTail->vm;
        assert(aux->id==2 && (!busy?aux->scriptId==8:true));
        assert(SecondaryShotBeamActive(g_SecondaryActorReferences,emitter)==1);
        const unsigned int offset=0xc430+emitter*4;
        memcpy(snapshot+offset,buffer+offset,4);
    }
    const unsigned int start=0xa58+freeIndex*sizeof(SecondaryShotView),end=start+sizeof(SecondaryShotView);
    assert(!memcmp(snapshot,buffer,start) && !memcmp(snapshot+end,buffer+end,ownerBytes-end));
    assert(g_SoundManagerQueue.effects.ids[0]==(sound>=0?sound:-1));
    if(sound>=0)assert(g_SoundManagerQueue.effects.counts[0]==1);
    assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
}
void Capacity()
{
    Reset(0,false,false,false,false,false);owner->records[0].state=1;
    SecondaryShotDescriptor descriptor={0};descriptor.emitter=1;descriptor.type=2;
    descriptor.angle=1000;descriptor.create=InitializeSecondaryShotTracking;
    memcpy(snapshot,buffer,ownerBytes);
    assert(CreateSecondaryShot(g_SecondaryActorReferences,NULL,&descriptor,0)==0);
    assert(!memcmp(snapshot,buffer,ownerBytes) && !file.unknown130 && !g_TextRandomState.calls);
    owner->records[0].state=0;SecondaryShotBeamActive(g_SecondaryActorReferences,1)=17;
    memcpy(snapshot,buffer,ownerBytes);
    assert(CreateSecondaryShot(g_SecondaryActorReferences,NULL,&descriptor,0)==0);
    assert(!memcmp(snapshot,buffer,ownerBytes) && !file.unknown130 && !g_TextRandomState.calls);
}
}
int main()
{
    // Prepared actual-read storage and real providers; session/shot bootstrap,
    // other descriptor callbacks and original-game runtime remain separate.
    buffer=static_cast<unsigned char *>(malloc(ownerBytes));snapshot=static_cast<unsigned char *>(malloc(ownerBytes));
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    assert(buffer && snapshot && registry);owner=reinterpret_cast<SecondaryShotOwnerView *>(buffer);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(buffer);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;
        Example(0,0,0,0,false,false,false,false,false,false,40);
        Example(255,0,4,0.5f,true,false,true,false,true,false,-1);
        Example(3,1,2,995,false,false,true,false,false,false,40);
        Example(0,1,4,1000,true,false,false,false,false,false,-1);
        Example(255,1,4,1000,false,false,true,false,false,false,-1);
        Example(0,1,0,994.5f,false,true,true,false,true,false,40);
        Example(0,1,0,999,true,true,false,true,true,false,-1);
        // Float neighbors of the two emitter angle mode boundaries.
        Example(1,1,4,994.99993896484375f,false,false,false,false,false,false,-1);
        Example(2,1,4,999.99993896484375f,true,false,false,false,false,false,-1);
        Example(254,1,4,1000.00006103515625f,true,false,true,false,false,false,-1);
        Example(255,1,2,1000.0f,false,true,false,false,false,false,-1);
        Example(0,0,0,1000,false,false,true,false,false,false,-1);
        Example(0,0,0,-0.5f,true,false,false,false,false,true,40);
        Capacity();
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(registry);free(snapshot);free(buffer);return 0;
}
