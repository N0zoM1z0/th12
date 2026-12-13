#include "SessionBombModes45Update.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SessionObjectRectangleAreaService.hpp"
#include "SecondaryDamageAreas.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryInstructionPresentation.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
float g_AnimationTimeScale=1.0f;
RenderBatchView *g_RenderBatch;
SecondaryActorReferencesView *g_SecondaryActorReferences;
StageDistortionGateView *g_StageDistortionGate;
RandomStateView g_TextRandomState;
namespace
{
union {double align;unsigned char bytes[sizeof(SceneVmRegistryView)];} registry;
union {double align;unsigned char bytes[0xc59c];} reference;
union {double align;unsigned char bytes[sizeof(SessionVmOwner43c4View)];} ownerStorage;
union {double align;unsigned char bytes[sizeof(SceneAnimationVmView)];} vmStorage[3];
SecondaryContactDistortionView gate;
SessionVmOwner43c4View *owner;
SessionOwner43c4SweepFields *fields;
int frame,mode,soundCalls,lastSound,transitionCalls,effects,circles,rectangles,laserCalls,eventCalls;
unsigned int eventIds[2];
CameraVector effectPosition;
SceneAnimationVmView *Vm(int i){return reinterpret_cast<SceneAnimationVmView *>(vmStorage[i].bytes);}
SecondaryDamageAreaView &Area(int i){return reinterpret_cast<SecondaryDamageAreasView *>(reference.bytes)->records[i];}
void __fastcall Event(AnimationEventVmView *vm,int event)
{
    assert(event==1 && eventCalls<2);
    if(mode==5 && frame>=400)assert(effects==1);
    eventIds[eventCalls++]=vm->id;
}
void Reset(int which,int time,bool locked,bool missing)
{
    mode=which;frame=time;
    memset(&registry,0,sizeof(registry));memset(&reference,0,sizeof(reference));
    memset(&ownerStorage,0,sizeof(ownerStorage));memset(vmStorage,0,sizeof(vmStorage));memset(&gate,0,sizeof(gate));
    owner=reinterpret_cast<SessionVmOwner43c4View *>(ownerStorage.bytes);
    fields=reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(reference.bytes);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry.bytes);
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    g_MainRuntime.flags=locked?0x8000:0;
    fields->position.x=20;fields->position.y=100;fields->position.z=3;fields->value514=13;
    owner->firstTime.current=time;owner->firstTime.fraction=static_cast<float>(time);
    Vm(0)->scaleX=100;Vm(0)->scaleY=2.5f;Vm(0)->callback=Event;Vm(1)->callback=Event;
    owner->animationIds[0]=missing?0xdeadbeefu:PublishSceneVmPrimaryBack(Vm(0)).value;
    owner->animationIds[2]=PublishSceneVmPrimaryBack(Vm(1)).value;
    g_TextRandomState.seed=0x48ac;g_TextRandomState.calls=0;
    soundCalls=transitionCalls=effects=circles=rectangles=laserCalls=eventCalls=0;
}
float Radius()
{
    if(frame<180)return static_cast<float>(frame*48.0/180.0+16.0);
    if(frame<200)return static_cast<float>((frame-180.0)*416.0/20.0+64.0);
    return 480;
}
void CheckMode5(int time,bool locked,bool missing)
{
    Reset(5,time,locked,missing);
    RandomStateView expected=g_TextRandomState;
    CameraVector expectedEffect={0,0,0};
    if(!missing && time>=30)
    {
        if(time<250)
        {
            float unit=static_cast<float>(static_cast<float>(RandomNext32(&expected))*(1.0/4294967296.0));
            float distance=100*unit;
            float angleUnit=static_cast<float>(static_cast<float>(RandomNext32(&expected))*(1.0/2147483648.0)-1.0);
            float angle=static_cast<float>(angleUnit*static_cast<double>(3.14159265358979323846f));
            expectedEffect.x=static_cast<float>(cosf(angle)*distance+20);
            expectedEffect.y=static_cast<float>(sinf(angle)*distance+100);
            expectedEffect.z=3;
        }
        else
        {
            float u=static_cast<float>(static_cast<float>(RandomNext32(&expected))*(1.0/2147483648.0)-1.0);
            expectedEffect.x=static_cast<float>(u*192.0);
            u=static_cast<float>(static_cast<float>(RandomNext32(&expected))*(1.0/4294967296.0));
            expectedEffect.y=static_cast<float>(u*448.0);
        }
        expectedEffect.x=static_cast<float>(expectedEffect.x+32.0+192.0);
        expectedEffect.y=static_cast<float>(expectedEffect.y+16.0);
    }
    unsigned int first=owner->animationIds[0],second=owner->animationIds[2];
    assert(UpdateSessionBombMode5(owner)==(missing?-1:0));
    SecondaryContactOwnerView *ref=reinterpret_cast<SecondaryContactOwnerView *>(reference.bytes);
    assert(ref->graceTime.current==40 && ref->graceTime.previous==39);
    assert(g_MainRuntime.criticalDepth[10]==0);
    if(missing)
    {
        assert(eventCalls==1 && eventIds[0]==second && owner->animationIds[0]==0);
        assert(!effects && !circles && !soundCalls && !transitionCalls && fields->value514==13);
        return;
    }
    assert(effects==(time>=30?1:0) && g_TextRandomState.calls==expected.calls && g_TextRandomState.seed==expected.seed);
    if(effects)
    {
        assert(fabs(effectPosition.x-expectedEffect.x)<0.001f && fabs(effectPosition.y-expectedEffect.y)<0.001f);
        assert(effectPosition.z==expectedEffect.z && Vm(2)->flags.value==0x1234563fu);
    }
    assert(soundCalls==(time==180?1:0) && transitionCalls==soundCalls);
    if(time==0 || time==180)
    {
        SecondaryDamageAreaView &area=Area(0);
        assert(area.flags==3 && area.radius==(time==0?16.0f:80.0f));
        assert(area.scalar==(time==0?0.35555556416511536f:20.0f));
        assert(area.time.current==(time==0?180:100) && area.damage==(time==0?13:80));
        assert(!memcmp(&area.motion.position,&fields->position,sizeof(CameraVector)));
    }
    else assert(!Area(0).flags);
    if(time>=400)
    {
        assert(eventCalls==2 && eventIds[0]==first && eventIds[1]==second);
        assert(owner->animationIds[0]==0 && !circles && !laserCalls && fields->value514==13);
    }
    else assert(!eventCalls && owner->animationIds[0]==first && circles==1 && laserCalls==1 && fields->value514==2.5f);
}
void CheckMode4(int time,bool missing)
{
    Reset(4,time,false,missing);
    assert(UpdateSessionBombMode4(owner)==(missing?-1:0));
    assert(reinterpret_cast<SecondaryContactOwnerView *>(reference.bytes)->graceTime.current==40);
    if(missing)assert(!eventCalls && !rectangles && !soundCalls && !owner->animationIds[0]);
    else if(time>=240)assert(eventCalls==2 && soundCalls==1 && lastSound==46 && !rectangles && !owner->animationIds[0]);
    else assert(rectangles==1 && laserCalls==1 && fields->value514==2.5f && !soundCalls && !eventCalls);
}
}
void __stdcall QueueMenuSound(int sound)
{
    assert((mode==5 && frame==180 && sound==6) || (mode==4 && frame>=240 && sound==46 && eventCalls==2 && !owner->animationIds[0]));
    ++soundCalls;lastSound=sound;
}
void __stdcall InitializeSceneTransition(SceneTransitionView *transition,int kind,int duration,int a,int b,int c,int priority)
{
    assert(mode==5 && frame==180 && soundCalls==1 && !Area(0).flags);
    assert(transition->flags==2 && kind==8 && duration==4 && a==1 && b==60 && c==10 && priority==70);
    ++transitionCalls;::operator delete(transition);
}
AnimationVmId __stdcall CreateSecondaryRetainedEffect(int type,const void *input)
{
    assert(mode==5 && frame>=30 && type==5 && !effects && !circles && !eventCalls);
    if(frame==180)assert(Area(0).flags==3 && transitionCalls==1);
    effectPosition=*static_cast<const CameraVector *>(input);
    Vm(2)->flags.value=0x123456dfu;++effects;
    return PublishSceneVmPrimaryBack(Vm(2));
}
int __stdcall CleanupSessionActorRecordsInCircle(const CameraVector *center,float radius,int emit,int filter)
{
    assert(mode==5 && center==&fields->position && radius==Radius() && emit==1 && filter==1);
    assert(effects==(frame>=30?1:0));++circles;gate.flags|=1;return 0;
}
int __stdcall ApplyAreaToSessionObjects(const CameraVector *center,float radius,unsigned int flags,int protection)
{assert(circles==1 && center==&fields->position && radius==Radius() && flags==0 && protection==1);++laserCalls;return 0;}
int __stdcall CleanupSessionActorRecordsInRectangle(const CameraVector *center,const CameraVector *size,int emit)
{assert(mode==4 && center->y==224 && size->x==384 && size->y==448 && emit==1);++rectangles;gate.flags|=1;return 0;}
int __stdcall ApplyRectangleToSessionObjects(const CameraVector *,const CameraVector *,unsigned int flags)
{assert(rectangles==1 && flags==0);++laserCalls;return 0;}
struct ReplayRecordingWorkspacePrefixView;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
struct SecondaryMasterView;
SecondaryMasterView *g_SecondaryMaster;
int __stdcall ExecuteAnimationVm(AnimationVmView *){assert(false);return 0;}
void __stdcall ApplyStagePerspectiveCamera(StagePerspectiveCameraView *){assert(false);}
VmBindingBlockView::~VmBindingBlockView(){assert(false);}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    int frames[]={0,29,30,179,180,199,200,249,250,399,400};
    for(int locked=0;locked<2;++locked)
    {
        for(int i=0;i<sizeof(frames)/sizeof(frames[0]);++i)CheckMode5(frames[i],locked!=0,false);
        CheckMode5(250,locked!=0,true);
    }
    CheckMode4(239,false);CheckMode4(240,false);CheckMode4(0,true);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);return 0;
}
