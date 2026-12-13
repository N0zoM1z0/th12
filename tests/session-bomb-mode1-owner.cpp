#include "SessionBombAction.hpp"
#include "SessionBombMode1Records.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryDamageAreas.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionHostLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "AnimationVmEvents.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AngleMath.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

MainRuntimeView g_MainRuntime;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryMasterView *g_SecondaryMaster;
RenderBatchView *g_RenderBatch;
StageDistortionGateView *g_StageDistortionGate;
void *g_SessionOwner43c4,*g_SessionOwner43e4;
float g_AnimationTimeScale=1.0f;
namespace
{
union {double align;unsigned char bytes[sizeof(SecondaryContactOwnerView)];} refStorage;
union {double align;unsigned char bytes[sizeof(SecondaryMasterView)];} masterStorage;
union {double align;unsigned char bytes[sizeof(SceneVmRegistryView)];} registry;
union {double align;unsigned char bytes[sizeof(SceneAnimationVmView)];} vmStorage;
union {double align;unsigned char bytes[sizeof(SessionVmOwner43c4View)];} ownerStorage;
union {double align;unsigned char bytes[sizeof(SessionHostStorageView)];} hostStorage;
SecondaryContactDistortionView gate;
SceneAnimationFileView file;
SecondaryDamageAreaView areas[8];
SessionVmOwner43c4View *owner;
SecondaryContactOwnerView *reference;
int initCalls,motionCalls,finishCalls,transitionCalls,graceCalls,sweepCalls,soundCalls,panCalls,events;
unsigned int expectedFlags,expectedScore;
bool terminal;
SessionBombMode1Record *Records(){return static_cast<SessionBombMode1Record *>(owner->data);}
SceneAnimationVmView *Vm(){return reinterpret_cast<SceneAnimationVmView *>(vmStorage.bytes);}
unsigned int &MasterCounter(){return *reinterpret_cast<unsigned int *>(g_SecondaryMaster->unknown010+4);}
void __fastcall ObserveEvent(AnimationEventVmView *vm,int event)
{assert(vm->id==owner->animationIds[2] && event==1 && terminal && finishCalls>=8 && owner->data);++events;}
void Reset(bool locked,int elapsed,unsigned int flags,int selection)
{
    memset(&refStorage,0,sizeof(refStorage));memset(&masterStorage,0,sizeof(masterStorage));
    memset(&registry,0,sizeof(registry));memset(&vmStorage,0,sizeof(vmStorage));
    memset(&ownerStorage,0,sizeof(ownerStorage));memset(&hostStorage,0,sizeof(hostStorage));
    memset(&gate,0,sizeof(gate));memset(&file,0,sizeof(file));memset(areas,0,sizeof(areas));
    owner=reinterpret_cast<SessionVmOwner43c4View *>(ownerStorage.bytes);
    reference=reinterpret_cast<SecondaryContactOwnerView *>(refStorage.bytes);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(reference);
    g_SecondaryMaster=reinterpret_cast<SecondaryMasterView *>(masterStorage.bytes);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry.bytes);
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    g_SessionOwner43c4=owner;g_SessionOwner43e4=hostStorage.bytes;
    reinterpret_cast<SessionHostStorageView *>(hostStorage.bytes)->attachedFile=&file;
    reference->position.x=20;reference->position.y=100;reference->position.z=3;
    g_MainRuntime.flags=locked?0x8000:0;gate.elapsedFrames=elapsed;gate.flags=flags;gate.unknown080=123;
    owner->selectionGate=selection;expectedFlags=flags;expectedScore=123;
    if(flags&1){if(elapsed>=60){expectedFlags&=~0x22u;expectedScore=0;}else if(selection)expectedFlags|=0x20;}
    MasterCounter()=7;
    initCalls=motionCalls=finishCalls=transitionCalls=graceCalls=sweepCalls=soundCalls=panCalls=events=0;
    terminal=false;
    owner->data=malloc(64);memset(owner->data,0xcc,64);
}
void Run(bool locked,int elapsed,unsigned int flags,int selection,bool explicitExit)
{
    Reset(locked,elapsed,flags,selection);
    assert(StartSessionBombMode1(owner)==0);
    assert(soundCalls==1 && MasterCounter()==8 && gate.flags==expectedFlags && gate.unknown080==expectedScore);
    assert(owner->data && owner->animationIds[2]==Vm()->id && Vm()->id && file.unknown130==1);
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    assert(fields.value514==32 && fields.value518==10 && !memcmp(&fields.position,&reference->position,12));
    assert(g_MainRuntime.criticalDepth[9]==0);
    for(unsigned int i=0;i<8*sizeof(SessionBombMode1Record);++i)assert(static_cast<unsigned char *>(owner->data)[i]==0);
    owner->firstTime.previous=-1;owner->firstTime.current=0;
    assert(UpdateSessionBombMode1(owner)==0 && graceCalls==1 && initCalls==8 && motionCalls==8 && sweepCalls==1);
    float angle=NormalizeAngle(0);
    for(int i=0;i<8;++i)
    {
        SessionBombMode1Record &r=Records()[i];
        assert(r.index==i && r.enabled && r.motion.flags==1 && r.motion.radius==0);
        assert(r.motion.radialVelocity==0.04908738657832146f && r.area==areas+i && r.area->limit==300);
        assert(r.motion.angle==NormalizeAngle(NormalizeAngle(angle)));
        assert(!memcmp(&r.area->motion.position,&r.motion.position,sizeof(CameraVector)));
        angle=NormalizeAngle(static_cast<float>(angle+static_cast<double>(0.7853981852531433f)));
    }
    assert(reference->position.x==28); // Each initializer receives live reference, not a cached position.
    owner->firstTime.previous=0;
    areas[3].accumulated=300;
    assert(UpdateSessionBombMode1(owner)==0 && initCalls==8 && motionCalls==16 && finishCalls==1);
    assert(!Records()[3].enabled && panCalls==1 && transitionCalls==1 && sweepCalls==2);
    owner->firstTime.current=199;
    assert(UpdateSessionBombMode1(owner)==0 && motionCalls==23 && sweepCalls==3);
    terminal=true;
    if(explicitExit)
    {
        assert(EnterSessionOwner43c4Selection(owner)==0 && owner->selectionGate==0);
        assert(graceCalls==3);
    }
    else
    {
        owner->firstTime.current=200;
        assert(UpdateSessionBombMode1(owner)==-1 && owner->selectionGate==selection);
        assert(graceCalls==4);
    }
    assert(!owner->data && finishCalls==9 && events==1 && transitionCalls==2 && sweepCalls==3);
    assert(g_MainRuntime.criticalDepth[9]==0);
}
}
void __stdcall QueueMenuSound(int sound)
{assert(sound==0x33 && MasterCounter()==7);++soundCalls;}
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm()
{
    assert(owner->data && file.unknown130==1 && MasterCounter()==8);
    assert(g_MainRuntime.criticalDepth[9]==((g_MainRuntime.flags&0x8000)?1:0));return Vm();
}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm,int script)
{assert(this==&file && vm==Vm() && script==1 && vm->layer==23 && (vm->flags2&1));assert(vm->offset.x==244 && vm->offset.y==116 && vm->offset.z==3);vm->callback=ObserveEvent;}
void __stdcall SetSecondaryContactGraceTime(int frame){assert(frame==40);++graceCalls;}
void __stdcall InitializeSessionBombMode1Record(SessionBombMode1Record *record,const CameraVector *origin,int index)
{
    assert(index==initCalls && record==Records()+index && origin==&reference->position && origin->x==20+index);
    record->motion.velocity=*origin;record->index=index;record->enabled=1;record->area=areas+index;
    record->animationId=index+100;reference->position.x+=1;++initCalls;
}
int __stdcall UpdateSessionBombMode1Record(SessionBombMode1Record *record)
{assert(record->enabled && record->area==areas+record->index);++motionCalls;record->motion.position.x+=1;record->motion.position.y=100+static_cast<float>(record->index);return ++record->time.current;}
void __stdcall FinishSessionBombMode1Record(SessionBombMode1Record *record)
{
    if(!terminal)assert(record==Records()+3 && record->area->accumulated==300);
    else assert(record==Records()+(finishCalls-1));
    record->animationId=0;record->enabled=0;record->area=NULL;++finishCalls;
}
void __stdcall QueuePositionedSound(int sound,float pan)
{assert(sound==0x1c && pan==2 && finishCalls==1 && !Records()[3].enabled);++panCalls;}
int __stdcall SweepSessionOwner43c4Circles(SessionVmOwner43c4View *value)
{assert(value==owner && !terminal && owner->data);++sweepCalls;return 0;}
void __stdcall InitializeSceneTransition(SceneTransitionView *transition,int kind,int duration,int a,int b,int c,int priority)
{
    assert(transition->flags==2 && kind==1 && duration==8 && a==6 && b==6 && c==0 && priority==70);
    assert(terminal?(!owner->data && events==1):(owner->data && panCalls==1));++transitionCalls;::operator delete(transition);
}
int __stdcall ExecuteAnimationVm(AnimationVmView *){assert(false);return 0;}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for(int locked=0;locked<2;++locked)for(int exit=0;exit<2;++exit)
    {Run(locked!=0,59,3,1,exit!=0);Run(locked!=0,60,0x23,1,exit!=0);Run(locked!=0,59,3,0,exit!=0);}
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);return 0;
}
