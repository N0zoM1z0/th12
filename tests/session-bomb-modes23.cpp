#include "SessionBombAction.hpp"
#include "SessionBombMode2Sweep.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SessionActorRectangleSweep.hpp"
#include "SessionObjectRectangleAreaService.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionHostLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>
#include <stdlib.h>

MainRuntimeView g_MainRuntime;
float g_AnimationTimeScale=1.0f;
RenderBatchView *g_RenderBatch;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryMasterView *g_SecondaryMaster;
StageDistortionGateView *g_StageDistortionGate;
void *g_SessionOwner43c4,*g_SessionOwner43e4;
namespace
{
union {double align;unsigned char bytes[sizeof(SceneVmRegistryView)];} registry;
union {double align;unsigned char bytes[sizeof(SecondaryContactOwnerView)];} refStorage;
union {double align;unsigned char bytes[sizeof(SecondaryMasterView)];} masterStorage;
union {double align;unsigned char bytes[sizeof(SessionVmOwner43c4View)];} ownerStorage;
union {double align;unsigned char bytes[sizeof(SessionHostStorageView)];} hostStorage;
union {double align;unsigned char bytes[sizeof(SceneAnimationVmView)];} vms[2];
SecondaryContactDistortionView gate;
SceneAnimationFileView referenceFile,overlayFile;
SessionVmOwner43c4View *owner;
SessionOwner43c4SweepFields *fields;
SecondaryContactOwnerView *reference;
int mode,soundCalls,allocateCalls,bindCalls,transitionCalls,recordCalls,laserCalls,eventCalls;
unsigned int eventIds[4];
unsigned int expectedFlags,expectedScore;
SceneAnimationVmView *Vm(int index){return reinterpret_cast<SceneAnimationVmView *>(vms[index].bytes);}
unsigned int &MasterCounter(){return *reinterpret_cast<unsigned int *>(g_SecondaryMaster->unknown010+4);}
float &Movement(){return *reinterpret_cast<float *>(refStorage.bytes+0x825c);}
unsigned int &AlphaTarget(){return *reinterpret_cast<unsigned int *>(vms[1].bytes+0x27c);}
void __fastcall ObserveEvent(AnimationEventVmView *vm,int event)
{
    assert(event==1 && eventCalls<4);
    eventIds[eventCalls++]=vm->id;
}
void Reset(int which,bool locked,int elapsed,unsigned int flags,int selection)
{
    mode=which; memset(&registry,0,sizeof(registry));memset(&refStorage,0,sizeof(refStorage));
    memset(&masterStorage,0,sizeof(masterStorage));memset(&ownerStorage,0,sizeof(ownerStorage));
    memset(&hostStorage,0,sizeof(hostStorage));memset(vms,0,sizeof(vms));
    memset(&gate,0,sizeof(gate));memset(&referenceFile,0,sizeof(referenceFile));memset(&overlayFile,0,sizeof(overlayFile));
    owner=reinterpret_cast<SessionVmOwner43c4View *>(ownerStorage.bytes);
    fields=reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    reference=reinterpret_cast<SecondaryContactOwnerView *>(refStorage.bytes);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(reference);
    g_SecondaryMaster=reinterpret_cast<SecondaryMasterView *>(masterStorage.bytes);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry.bytes);
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    g_SessionOwner43c4=owner;g_SessionOwner43e4=hostStorage.bytes;
    reinterpret_cast<SessionHostStorageView *>(hostStorage.bytes)->attachedFile=&overlayFile;
    reference->file=&referenceFile;reference->position.x=20;reference->position.y=300;reference->position.z=3;
    owner->selectionGate=selection; gate.elapsedFrames=elapsed;gate.flags=flags;gate.unknown080=123;
    expectedFlags=flags;expectedScore=123;
    if(flags&1){if(elapsed>=60){expectedFlags&=~0x22u;expectedScore=0;}else if(selection)expectedFlags|=0x20;}
    MasterCounter()=7;Movement()=0.7f;reference->graceTime.current=17;
    g_MainRuntime.flags=locked?0x8000:0;
    soundCalls=allocateCalls=bindCalls=transitionCalls=recordCalls=laserCalls=eventCalls=0;
}
void CheckStart()
{
    assert((mode==2?StartSessionBombMode2(owner):StartSessionBombMode3(owner))==0);
    assert(soundCalls==1 && allocateCalls==2 && bindCalls==2 && transitionCalls==1);
    assert(owner->animationIds[0]==Vm(0)->id && owner->animationIds[2]==Vm(1)->id);
    assert(Vm(0)->id && Vm(1)->id && Vm(0)->id!=Vm(1)->id);
    assert(referenceFile.unknown130==1 && overlayFile.unknown130==1);
    assert(fields->value514==32 && fields->value518==10);
    assert(!memcmp(&fields->position,&reference->position,sizeof(CameraVector)));
    assert(gate.flags==expectedFlags && gate.unknown080==expectedScore && MasterCounter()==8);
    assert(reference->graceTime.current==(mode==2?120:17));
    if(mode==2)assert(Vm(1)->color==0xe0123456u && AlphaTarget()==0xe0);
    else assert(Vm(1)->color==0xff123456u && AlphaTarget()==0x12345678u);
    assert(g_MainRuntime.criticalDepth[9]==0);
}
void Run(int which,bool locked,int elapsed,unsigned int flags,int selection)
{
    Reset(which,locked,elapsed,flags,selection);CheckStart();
    unsigned int mainId=owner->animationIds[0],overlayId=owner->animationIds[2];
    if(mode==2)
    {
        reference->position.x=33;reference->position.y=310;reference->position.z=4;
        owner->firstTime.current=300;
        assert(UpdateSessionBombMode2(owner)==0 && recordCalls==3 && laserCalls==3);
        assert(Movement()==0.2f && reference->graceTime.current==40);
        assert(!memcmp(&fields->position,&reference->position,sizeof(CameraVector)));
        assert(Vm(0)->offset.x==257 && Vm(0)->offset.y==326 && Vm(0)->offset.z==4);
        owner->firstTime.current=301;
        assert(UpdateSessionBombMode2(owner)==-1 && eventCalls==2);
        assert(eventIds[0]==mainId && eventIds[1]==overlayId && Movement()==1.0f);
        assert(owner->animationIds[0]==mainId && owner->animationIds[2]==overlayId);
        owner->animationIds[0]=0xdeadbeefu;Movement()=0.2f;eventCalls=0;
        assert(UpdateSessionBombMode2(owner)==-1 && owner->animationIds[0]==0);
        assert(eventCalls==1 && eventIds[0]==overlayId && Movement()==0.2f);
    }
    else
    {
        Vm(0)->scaleY=0.75f;owner->firstTime.current=29;
        assert(UpdateSessionBombMode3(owner)==0 && fields->value514==0.75f && recordCalls==0);
        owner->firstTime.current=90;
        assert(UpdateSessionBombMode3(owner)==0 && recordCalls==1 && laserCalls==1);
        assert(reference->graceTime.current==40 && Movement()==0.7f);
        owner->firstTime.current=160;
        assert(UpdateSessionBombMode3(owner)==0 && owner->animationIds[0]==0 && eventCalls==2);
        assert(eventIds[0]==mainId && eventIds[1]==overlayId && owner->animationIds[2]==overlayId);
        assert(UpdateSessionBombMode3(owner)==-1 && eventCalls==2);
    }
}
}
void __stdcall QueueMenuSound(int sound)
{
    assert(sound==0x33 && fields->value514==32 && fields->value518==10);
    assert(!memcmp(&fields->position,&reference->position,sizeof(CameraVector)));
    assert(!allocateCalls && MasterCounter()==7);++soundCalls;
}
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm()
{
    assert(soundCalls==1 && allocateCalls<2);
    assert(g_MainRuntime.criticalDepth[9]==((g_MainRuntime.flags&0x8000)?1:0));
    SceneAnimationVmView *vm=Vm(allocateCalls++);
    vm->color=0xff123456u;vm->callback=ObserveEvent;
    if(vm==Vm(1))AlphaTarget()=0x12345678u;
    return vm;
}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm,int script)
{
    assert(vm==Vm(bindCalls) && vm->layer==23 && (vm->flags2&1));
    assert(this==(bindCalls?&overlayFile:&referenceFile));
    assert(script==(bindCalls?1:mode==2?0x10:0x18));
    if(bindCalls || mode==2)assert(vm->offset.x==244 && vm->offset.y==316 && vm->offset.z==3);
    else assert(vm->offset.x==0 && vm->offset.y==0 && vm->offset.z==0);
    ++bindCalls;
}
void SceneAnimationFileView::BindScriptAtPosition(SceneAnimationVmView *,int,const CameraVector *){assert(false);}
void __stdcall InitializeSceneTransition(SceneTransitionView *transition,int kind,int duration,int a,int b,int c,int priority)
{
    assert(transition->flags==2 && kind==8 && duration==(mode==2?3:2) && a==60 && b==(mode==2?240:120) && c==30 && priority==70);
    assert(owner->animationIds[0]==Vm(0)->id && Vm(0)->id && !owner->animationIds[2]);
    assert(MasterCounter()==8 && gate.flags==expectedFlags && gate.unknown080==expectedScore);
    assert(reference->graceTime.current==(mode==2?120:17) && g_MainRuntime.criticalDepth[9]==0);
    ++transitionCalls;::operator delete(transition);
}
int __stdcall CleanupSessionActorRecordsInRectangle(const CameraVector *center,const CameraVector *size,int emit)
{
    assert(recordCalls==laserCalls && emit==static_cast<int>(~gate.flags&1));
    if(mode==2){assert(center->x==33 && center->z==4);assert(size->x==(recordCalls==0?32:recordCalls==1?128:256));}
    else assert(center->x==0 && center->y==224 && size->x==384 && size->y==448);
    ++recordCalls;return 0;
}
int __stdcall ApplyRectangleToSessionObjects(const CameraVector *,const CameraVector *,unsigned int flags)
{assert(recordCalls==laserCalls+1 && flags==(~gate.flags&1));++laserCalls;return 0;}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for(int which=2;which<=3;++which)for(int locked=0;locked<2;++locked)
    {Run(which,locked!=0,59,3,1);Run(which,locked!=0,60,0x23,1);Run(which,locked!=0,59,3,0);Run(which,locked!=0,60,0x20,1);}
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);return 0;
}

// Unrelated functions in the timer/event TUs retain these references in
// normal compilation. They are not executed by the focused mode fixture.
struct ReplayRecordingWorkspacePrefixView;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
int __stdcall ExecuteAnimationVm(AnimationVmView *) { assert(false); return 0; }
