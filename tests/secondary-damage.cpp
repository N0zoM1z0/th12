#include "SecondaryDamage.hpp"
#include "SecondaryActorInstructionHooks.hpp"
#include "SecondaryGraze.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SecondaryShotBurst.hpp"
#include "SecondarySpecialDamageDispatch.hpp"
#include "AnimationVmExecutionState.hpp"
#include "SceneAnimationFactory.hpp"
#include "SessionHostState.hpp"
#include "StageSceneObjects.hpp"
#include "MainRuntime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime={0};
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryActorReferencesView *g_SecondaryActorReferences;
void *g_SessionOwner43c4,*g_SessionOwner43e4;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
StageDistortionGateView *g_StageDistortionGate;
ActorInstructionPair g_ActorInstructionExternalPair={0,0};
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
RandomStateView g_PrimaryRandomState={0x1234,0,0},g_TextRandomState={0x5678,0,0};
CameraVector g_AnimationExternalVector={0,0,0};
float g_AnimationTimeScale=1.0f;
RenderVertex g_AnimationQuad[4];

// One prepared data contribution models canonical settings+4 score aliasing.
// The driver checks COFF offsets before linking; main checks runtime addresses.
#pragma data_seg(".dmgs")
extern "C" int SecondaryDamageSettingsStart=0;
int g_SecondaryActorScore=0;
extern "C" unsigned char SecondaryDamageSettingsTail[0xb0]={0};
#pragma data_seg()
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_SecondaryDamageSettingsStart")

namespace
{
const unsigned int ownerBytes=0xc440+16;
unsigned char *buffer,*before;
SecondaryDamageOwnerView *owner;
SessionVmOwner43c4View *session;
SceneVmRegistryView *registry;
SceneAnimationFileView file;
SecondaryShotDescriptor descriptor;
AnimationVmInstruction halt={2,8,0,0};
unsigned char *scripts[256];
CameraVector target={0,50,99},extent={32,32,-99};

float FloatBits(unsigned int bits)
{
    float value;memcpy(&value,&bits,4);return value;
}
void Reset()
{
    memset(buffer,0xa5,ownerBytes);memset(registry,0,sizeof(*registry));
    memset(session,0,sizeof(*session));owner->file=&file;
    owner->frame.previous=0;owner->frame.current=1;
    for(int i=0;i<256;++i)owner->shots[i].state=2;
    for(int j=0;j<128;++j)owner->areas[j].flags=0;
    SecondaryShotBeamActive(g_SecondaryActorReferences,0)=0;
    SecondaryShotBeamActive(g_SecondaryActorReferences,1)=0;
    memset(&g_SessionSettings,0,sizeof(g_SessionSettings));g_SecondaryActorScore=10;
    file.index=7;file.unknown130=0;file.busy=0;file.scripts=scripts;
    memset(&descriptor,0,sizeof(descriptor));descriptor.damage=5;
    descriptor.width=descriptor.height=24;descriptor.speed=8;
    descriptor.script=2;descriptor.hitScript=9;descriptor.sound=-1;
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int k=0;k<12;++k)g_SoundManagerQueue.effects.ids[k]=-1;
    g_TextRandomState.seed=0x5678;g_TextRandomState.calls=0;
    target.x=0;target.y=50;target.z=99;extent.x=extent.y=32;extent.z=-99;
}
SecondaryShotView &Shot(int type,int amount,int slot=0)
{
    descriptor.type=static_cast<unsigned char>(type);descriptor.damage=static_cast<short>(amount);
    SecondaryShotView &shot=owner->shots[slot];
    memset(&shot,0,sizeof(shot));
    CameraVector position={0,50,3.5f};
    assert(CreateSecondaryShot(g_SecondaryActorReferences,&position,&descriptor,0)==0);
    SceneAnimationVmView *vm=registry->first->vm;vm->rotation.z=1.25f;
    assert(shot.animationId==1 && vm->id==1);return shot;
}
SecondaryDamageAreaView &Area(unsigned int flags,int amount,int slot=0)
{
    SecondaryDamageAreaView &area=owner->areas[slot];memset(&area,0,sizeof(area));
    area.flags=flags;area.damage=amount;area.limit=999999;area.period=4;
    area.time.previous=0;area.time.current=1;
    area.motion.position.x=0;area.motion.position.y=50;
    area.radius=1;area.width=area.height=2;return area;
}
void Ordinary(int type,int gate,int amount,int expectedDamage)
{
    Reset();SecondaryShotView &shot=Shot(type,amount);session->selectionGate=gate;
    // Keep dispatch at its native zero index while independently testing gate.
    SecondaryShotView expected=shot;CameraVector velocity=shot.motion.velocity;
    SceneAnimationVmView *oldVm=registry->first->vm;
    assert(ComputeSecondaryDamage(&target,&extent)==expectedDamage);
    assert(shot.state==2 && shot.hit==1 && shot.animationId==2 && shot.descriptor==&descriptor);
    assert(shot.motion.speed==1 && shot.motion.position.z==0.1f);
    assert(!memcmp(&shot.motion.velocity,&velocity,sizeof(velocity)));
    assert(shot.motion.position.x==expected.motion.position.x && shot.motion.position.y==expected.motion.position.y);
    assert(oldVm->flags.value&0x10000000u);
    SceneAnimationVmView *vm=registry->firstTail->vm;
    assert(vm->id==2 && vm->scriptId==(type==3 && gate?15:14) && vm->layer==23);
    assert((vm->flags.value&4) && vm->rotation.z==1.25f);
    assert(vm->offset.x==shot.motion.position.x+224.0 && vm->offset.y==66 && vm->offset.z==0.1f);
    assert(g_SecondaryActorScore==10+(expectedDamage/10+10)/10);
    unsigned int requests=file.unknown130;
    assert(ComputeSecondaryDamage(&target,&extent)==0 && file.unknown130==requests);
}
void LastSlots()
{
    Reset();
    SecondaryShotView &shot=Shot(3,5,255);
    SecondaryDamageAreaView &area=Area(1,7,127);
    area.limit=7;
    assert(shot.state==1 && owner->shots[254].state==2 && owner->areas[126].flags==0);
    assert(ComputeSecondaryDamage(&target,&extent)==12);
    assert(shot.state==2 && shot.hit==1 && shot.animationId==2);
    assert(registry->firstTail->vm->scriptId==14 && file.unknown130==2);
    assert(area.accumulated==7 && area.damage==0 && area.flags==1);
    assert(owner->shots[254].state==2 && owner->areas[126].flags==0);
    assert(ComputeSecondaryDamage(&target,&extent)==0 && g_SecondaryActorScore==11);
    assert(area.accumulated==7 && file.unknown130==2);
}
void Sustained()
{
    Reset();SecondaryShotView &beam=Shot(2,5);beam.time.previous=2;beam.time.current=3;
    SceneAnimationVmView *vm=registry->first->vm;vm->event=-9;
    assert(ComputeSecondaryDamage(&target,&extent)==0);
    assert(beam.hit==1 && beam.signaled==1 && vm->event==2 && beam.state==1);
    assert(g_SecondaryActorScore==10 && file.unknown130==2); // beam auxiliary VM
    vm->event=-7;beam.time.previous=3;beam.time.current=4;
    assert(ComputeSecondaryDamage(&target,&extent)==5 && vm->event==-7 && beam.state==1);
    beam.time.previous=4;assert(ComputeSecondaryDamage(&target,&extent)==0);
    Reset();SecondaryShotView &shot=Shot(4,5);vm=registry->first->vm;vm->event=-9;
    assert(ComputeSecondaryDamage(&target,&extent)==5 && shot.state==1 && shot.hit==1 && vm->event==-9);
    shot.time.current=3;shot.time.previous=2;assert(ComputeSecondaryDamage(&target,&extent)==0);
    // Type2's second rounded Y shift makes a point above the ordinary top hit.
    Reset();Shot(2,5);target.y=30;extent.x=extent.y=0;
    assert(ComputeSecondaryDamage(&target,&extent)==5);
    Reset();Shot(4,5);target.y=30;extent.x=extent.y=0;
    assert(ComputeSecondaryDamage(&target,&extent)==0);
}
void Burst(bool capacity)
{
    Reset();descriptor.hit=EmitSecondaryShotHitBurst;
    SecondaryShotView &original=Shot(0,3);
    if(capacity)
        for(int i=1;i<=6;++i)memset(&owner->shots[i],0,sizeof(owner->shots[i]));
    assert(ComputeSecondaryDamage(&target,&extent)==(capacity?15:3));
    assert(original.state==2 && original.hit==1 && original.motion.speed==1);
    assert(g_TextRandomState.calls==2 && g_SecondaryActorScore==11);
    assert(registry->nextId==(capacity?8u:2u));
    for(int j=1;j<=6 && capacity;++j)
    {
        const SecondaryShotView &shot=owner->shots[j];
        assert(shot.state==1 && shot.hit==1 && shot.damage==2);
        assert(shot.descriptor==&g_SecondaryBurstShotDescriptor);
    }
    assert(g_SoundManagerQueue.effects.ids[0]==(capacity?40:-1));
    if(capacity)assert(g_SoundManagerQueue.effects.counts[0]==6);
}
void AreaGeometry()
{
    const struct { float x,y; unsigned int outsideX,outsideY; } edges[]={
        { -1,50,0xbf800001,0x42480000 },{ 1,50,0x3f800001,0x42480000 },
        { 0,49,0,0x4243ffff },{ 0,51,0,0x424c0001 }};
    for(unsigned int i=0;i<sizeof(edges)/sizeof(edges[0]);++i)
    {
        Reset();extent.x=extent.y=0;SecondaryDamageAreaView &box=Area(1,5);
        target.x=edges[i].x;target.y=edges[i].y;
        assert(ComputeSecondaryDamage(&target,&extent)==5 && box.accumulated==5);
        target.x=FloatBits(edges[i].outsideX);target.y=FloatBits(edges[i].outsideY);
        assert(ComputeSecondaryDamage(&target,&extent)==0 && box.accumulated==5);
    }
    // Area bounds retain precision, unlike the rounded shot box below.
    Reset();extent.x=extent.y=0;SecondaryDamageAreaView &area=Area(1,5);
    area.motion.position.x=16777218;area.width=3;target.x=16777216;
    assert(ComputeSecondaryDamage(&target,&extent)==0);
    Reset();extent.x=extent.y=0;SecondaryShotView &shot=Shot(4,5);
    shot.motion.position.x=16777218;shot.width=3;target.x=16777216;
    assert(ComputeSecondaryDamage(&target,&extent)==5);
    Reset();extent.x=extent.y=0;Area(3,5);target.x=1;target.y=50.0001f;
    assert(ComputeSecondaryDamage(&target,&extent)==5); // float-rounded squared distance
    Reset();extent.x=extent.y=0;Area(3,5);target.x=FloatBits(0x3f800001);
    assert(ComputeSecondaryDamage(&target,&extent)==0);
    Reset();extent.x=extent.y=0;Area(3,5).radius=-1;target.x=1;
    assert(ComputeSecondaryDamage(&target,&extent)==5);
    Reset();extent.x=extent.y=0;SecondaryDamageAreaView &rot=Area(1,5);
    rot.width=4;rot.height=2;rot.angle=1.5707963705062866f;target.x=0.9f;target.y=51.5f;
    assert(ComputeSecondaryDamage(&target,&extent)==5);
    target.x=1.1f;assert(ComputeSecondaryDamage(&target,&extent)==0);
    target.x=-0.9f;target.y=48.5f;assert(ComputeSecondaryDamage(&target,&extent)==5);
    target.y=47.9f;assert(ComputeSecondaryDamage(&target,&extent)==0);
    Reset();Area(1,5).angle=0.7853981852531433f;extent.x=2;extent.y=0;target.x=2.2f;
    assert(ComputeSecondaryDamage(&target,&extent)==0); // target dimensions are not rotated
    Reset();Area(1,5).angle=FloatBits(0x7fc12345);
    assert(ComputeSecondaryDamage(&target,&extent)==5);
    Reset();Area(3,5).radius=FloatBits(0x7fc12345);
    assert(ComputeSecondaryDamage(&target,&extent)==5);
    const int sustainedTypes[]={2,4};
    for(unsigned int i=0;i<sizeof(sustainedTypes)/sizeof(sustainedTypes[0]);++i)
    {
        int type=sustainedTypes[i];
        Reset();Shot(type,5);target.y=FloatBits(0x7fc12345);
        assert(ComputeSecondaryDamage(&target,&extent)==5); // unordered target bottom passes
        Reset();SecondaryShotView &below=Shot(type,5);
        below.motion.position.y=-50;target.y=-50;extent.x=extent.y=0;
        assert(ComputeSecondaryDamage(&target,&extent)==0 && !below.hit && !below.signaled);
        Reset();SecondaryShotView &touching=Shot(type,5);
        touching.motion.position.y=0;target.y=0;extent.x=extent.y=0;
        assert(ComputeSecondaryDamage(&target,&extent)==5 && touching.hit==1);
        assert(touching.signaled==(type==2));
    }
}
void AreaGatesAndScore()
{
    const struct { int previous,current,period,result; } cases[]={
        {3,4,4,0},{4,4,4,5},{4,5,4,5},{0,0,0,5},{-5,-4,4,0},{-4,-3,4,5}};
    for(unsigned int i=0;i<sizeof(cases)/sizeof(cases[0]);++i)
    {
        Reset();SecondaryDamageAreaView &a=Area(3,5);
        a.time.previous=cases[i].previous;a.time.current=cases[i].current;a.period=cases[i].period;
        assert(ComputeSecondaryDamage(&target,&extent)==cases[i].result);
    }
    Reset();SecondaryDamageAreaView &a=Area(3,5);a.accumulated=8;a.limit=10;
    assert(ComputeSecondaryDamage(&target,&extent)==5 && a.accumulated==13 && !a.damage && a.flags==3);
    assert(ComputeSecondaryDamage(&target,&extent)==0 && a.accumulated==13 && a.flags==3);
    Reset();Area(3,100);
    assert(ComputeSecondaryDamage(&target,&extent)==80 && owner->areas[0].accumulated==100);
    Reset();Area(3,-200);assert(ComputeSecondaryDamage(&target,&extent)==-200 && g_SecondaryActorScore==9);
    Reset();Area(3,-1);assert(ComputeSecondaryDamage(&target,&extent)==-1 && g_SecondaryActorScore==11);
    Reset();Area(3,1).accumulated=INT_MAX;g_SecondaryActorScore=INT_MAX;
    assert(ComputeSecondaryDamage(&target,&extent)==1 && owner->areas[0].accumulated==INT_MIN);
    assert(owner->areas[0].damage==1 && g_SecondaryActorScore==INT_MIN);
    Reset();Area(3,1);g_SecondaryActorScore=999999999;
    assert(ComputeSecondaryDamage(&target,&extent)==1 && g_SecondaryActorScore==999999999);
    Reset();g_SecondaryActorScore=1000000005;
    assert(ComputeSecondaryDamage(&target,&extent)==0 && g_SecondaryActorScore==1000000005);
}
void Special()
{
    Reset();session->selectionGate=1;
    SecondarySpecialDamageSettingsView &settings=
        *reinterpret_cast<SecondarySpecialDamageSettingsView *>(&g_SessionSettings);
    settings.primary=2;settings.secondary=0;Area(3,5);Shot(4,3);
    assert(ComputeSecondaryDamage(&target,&extent)==22);
    Reset();session->selectionGate=1;
    settings.primary=1;settings.secondary=0;session->firstTime.previous=3;session->firstTime.current=4;
    SecondarySpecialDamageView *special=reinterpret_cast<SecondarySpecialDamageView *>(session);
    special->x=0;special->y=50;target.y=-50;extent.x=extent.y=0;
    assert(ComputeSecondaryDamage(&target,&extent)==70);
    Reset();session->selectionGate=1;settings.primary=1;settings.secondary=1;
    session->firstTime.current=30;session->firstTime.fraction=30;target.y=447;
    assert(ComputeSecondaryDamage(&target,&extent)==0);
    target.y=448;assert(ComputeSecondaryDamage(&target,&extent)==16);
}

void ActorRingHook()
{
    SecondaryActorConstructionState *state=static_cast<SecondaryActorConstructionState *>(calloc(1,sizeof(*state)));
    assert(state);
    const int amounts[]={0,1,2,4,8,20,100,-1};
    const int expected[]={0,30,49,57,72,80,80,-31};
    for(unsigned int i=0;i<sizeof(amounts)/sizeof(amounts[0]);++i)
    {
        Reset();state->world.position=target;state->counter.value=2;state->counter.unknown004=4;
        state->animationIds[0]=CreateSceneAnimationVmId(&file,0,7,NULL,0).value;
        SceneAnimationVmView *vm=registry->first->vm;vm->rotation.z=0.5f;
        vm->scaleX=19;vm->scaleY=20;
        SecondaryDamageAreaView &area=Area(3,amounts[i]);area.radius=1000;
        assert(state->ComputeRingDamage()==expected[i]);
        assert(area.accumulated==31*amounts[i] && vm->flags.value&4);
        assert(vm->rotation.x==static_cast<float>((2*5.890486240386963)/4+0.39269909262657166));
        assert(vm->scaleX==19 && vm->scaleY==20 && registry->nextId==1);
    }
    free(state);
}
void ActorContactHook()
{
    SecondaryActorConstructionState *state=static_cast<SecondaryActorConstructionState *>(calloc(1,sizeof(*state)));
    SecondaryHostFilesView *files=static_cast<SecondaryHostFilesView *>(calloc(1,sizeof(*files)));
    SecondaryContactConfigView config={0,3};SecondaryContactDistortionView gate={0};
    assert(state && files);g_SecondaryActorFiles=files;
    files->file=reinterpret_cast<AnimationFileView *>(&file);
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    const int frames[]={0,3,-3,1,-1};
    for(unsigned int i=0;i<sizeof(frames)/sizeof(frames[0]);++i)
    {
        Reset();SecondaryContactOwnerView &contact=*reinterpret_cast<SecondaryContactOwnerView *>(owner);
        memset(&contact,0,sizeof(contact));contact.file=&file;contact.config=&config;
        contact.state=1;contact.graceTime.current=1;
        contact.position.x=0;contact.position.y=94;contact.position.z=12;
        *reinterpret_cast<float *>(buffer+0x9e4)=3;*reinterpret_cast<float *>(buffer+0x9e8)=3;
        state->world.position.x=0;state->world.position.y=50;state->world.position.z=99;
        state->frame.current=frames[i];state->flags=0x200;
        *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(state)+0x24c)=8;
        *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(state)+0x250)=32;
        state->animationIds[0]=CreateSceneAnimationVmId(&file,0,7,NULL,0).value;
        SceneAnimationVmView *vm=registry->first->vm;vm->rotation.z=0;
        SecondaryGrazeSettingsView &graze=*reinterpret_cast<SecondaryGrazeSettingsView *>(&g_SessionSettings);
        graze.value=0;graze.count=0;graze.limit=1000;
        assert(state->CheckHookContact()==0);
        const int count=frames[i]%3==0?2:0;
        assert(graze.count==count && graze.value==count*100);
        assert(file.unknown130==1u+count && registry->nextId==1u+count && contact.state==1);
        if(count)
        {
            assert(registry->firstTail->vm->scriptId==144 && registry->firstTail->vm->layer==23);
            assert(registry->firstTail->vm->offset.x==224 && registry->firstTail->vm->offset.y==110);
            assert(registry->firstTail->vm->offset.z==12 && g_SoundManagerQueue.effects.counts[0]==2);
        }
    }
    // Real inner circle transition precedes the rectangle; its state4 suppresses
    // another transition. The original third stack component is not asserted.
    Reset();SecondaryContactOwnerView &contact=*reinterpret_cast<SecondaryContactOwnerView *>(owner);
    memset(&contact,0,sizeof(contact));contact.file=&file;contact.config=&config;
    contact.state=1;contact.position.x=24;contact.position.y=50;contact.position.z=12;
    *reinterpret_cast<float *>(buffer+0x9e4)=3;*reinterpret_cast<float *>(buffer+0x9e8)=3;
    state->flags=0;state->animationIds[0]=CreateSceneAnimationVmId(&file,0,7,NULL,0).value;
    registry->first->vm->rotation.z=0;
    assert(state->CheckHookContact()==0 && contact.state==4 && contact.graceTime.current==6);
    assert(file.unknown130==34 && registry->nextId==34 && registry->executedScripts==35);
    assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
    g_StageDistortionGate=0;g_SecondaryActorFiles=0;free(files);free(state);
}

}
int main()
{
    assert(reinterpret_cast<unsigned char *>(&g_SecondaryActorScore)==
        reinterpret_cast<unsigned char *>(&g_SessionSettings)+4);
    buffer=static_cast<unsigned char *>(malloc(ownerBytes));before=static_cast<unsigned char *>(malloc(ownerBytes));
    registry=static_cast<SceneVmRegistryView *>(calloc(1,sizeof(*registry)));
    session=static_cast<SessionVmOwner43c4View *>(calloc(1,sizeof(*session)));
    assert(buffer && before && registry && session);owner=reinterpret_cast<SecondaryDamageOwnerView *>(buffer);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(buffer);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry);g_SessionOwner43c4=session;
    for(int i=0;i<256;++i)scripts[i]=reinterpret_cast<unsigned char *>(&halt);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    for(int locking=0;locking<2;++locking)
    {
        g_MainRuntime.flags=locking?0x8000:0;Reset();owner->frame.current=owner->frame.previous;
        memcpy(before,buffer,ownerBytes);g_SessionOwner43c4=NULL;
        assert(ComputeSecondaryDamage(NULL,NULL)==0 && !memcmp(before,buffer,ownerBytes));
        g_SessionOwner43c4=session;
        Ordinary(0,0,5,5);Ordinary(3,0,5,5);Ordinary(3,1,5,6);Ordinary(3,1,-5,-6);
        LastSlots();Sustained();Burst(true);Burst(false);AreaGeometry();AreaGatesAndScore();Special();ActorRingHook();ActorContactHook();
        assert(!g_MainRuntime.criticalDepth[9] && !g_MainRuntime.criticalDepth[10]);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(session);free(registry);free(before);free(buffer);return 0;
}
