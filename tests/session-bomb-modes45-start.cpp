#include "SessionBombAction.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionHostLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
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
int mode,soundCalls,allocateCalls,bindCalls,transitionCalls;
unsigned int expectedFlags,expectedScore;
bool movePosition;
SceneAnimationVmView *Vm(int index){return reinterpret_cast<SceneAnimationVmView *>(vms[index].bytes);}
unsigned int &MasterCounter(){return *reinterpret_cast<unsigned int *>(g_SecondaryMaster->unknown010+4);}
void Run(int which,bool locked,int elapsed,unsigned int flags,int selection,bool move)
{
    mode=which;movePosition=move;
    memset(&registry,0,sizeof(registry));memset(&refStorage,0,sizeof(refStorage));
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
    owner->selectionGate=selection;gate.elapsedFrames=elapsed;gate.flags=flags;gate.unknown080=123;
    expectedFlags=flags;expectedScore=123;
    if(flags&1){if(elapsed>=60){expectedFlags&=~0x22u;expectedScore=0;}else if(selection)expectedFlags|=0x20;}
    MasterCounter()=7;reference->graceTime.current=17;
    g_MainRuntime.flags=locked?0x8000:0;
    soundCalls=allocateCalls=bindCalls=transitionCalls=0;
    assert((mode==4?StartSessionBombMode4(owner):StartSessionBombMode5(owner))==0);
    assert(soundCalls==1 && allocateCalls==2 && bindCalls==2 && transitionCalls==(mode==4?1:0));
    assert(owner->animationIds[0]==Vm(0)->id && owner->animationIds[2]==Vm(1)->id);
    assert(Vm(0)->id && Vm(1)->id && Vm(0)->id!=Vm(1)->id);
    assert(referenceFile.unknown130==1 && overlayFile.unknown130==1);
    assert(fields->value514==32 && fields->value518==10);
    assert(fields->position.x==(move?40:20) && fields->position.y==(move?120:300) && fields->position.z==(move?8:3));
    assert(gate.flags==expectedFlags && gate.unknown080==expectedScore && MasterCounter()==8);
    assert(reference->graceTime.current==17 && g_MainRuntime.criticalDepth[9]==0);
    assert(Vm(1)->offset.x==(move?264:244) && Vm(1)->offset.y==(move?136:316) && Vm(1)->offset.z==(move?8:3));
}
}
void __stdcall QueueMenuSound(int sound)
{
    assert(sound==(mode==4?0x33:0x1f) && fields->value514==32 && fields->value518==10);
    assert(!memcmp(&fields->position,&reference->position,sizeof(CameraVector)));
    assert(!allocateCalls && MasterCounter()==7);++soundCalls;
}
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm()
{
    assert(soundCalls==1 && allocateCalls<2);
    assert(g_MainRuntime.criticalDepth[9]==((g_MainRuntime.flags&0x8000)?1:0));
    if(allocateCalls==1)
        assert(owner->animationIds[0]==Vm(0)->id && MasterCounter()==8 && gate.flags==expectedFlags && transitionCalls==(mode==4?1:0));
    return Vm(allocateCalls++);
}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm,int script)
{
    assert(vm==Vm(bindCalls) && vm->layer==23 && (vm->flags2&1));
    assert(this==(bindCalls?&overlayFile:&referenceFile));
    assert(script==(bindCalls?1:mode==4?0x13:0x15));
    if(!bindCalls)
    {
        if(mode==4)assert(vm->offset.x==0 && vm->offset.y==0 && vm->offset.z==0);
        else assert(vm->offset.x==244 && vm->offset.y==316 && vm->offset.z==3);
        if(movePosition){fields->position.x=40;fields->position.y=120;fields->position.z=8;}
    }
    ++bindCalls;
}
void SceneAnimationFileView::BindScriptAtPosition(SceneAnimationVmView *,int,const CameraVector *){assert(false);}
void __stdcall InitializeSceneTransition(SceneTransitionView *transition,int kind,int duration,int a,int b,int c,int priority)
{
    assert(mode==4 && transition->flags==2 && kind==8 && duration==2 && a==180 && b==60 && c==1 && priority==70);
    assert(owner->animationIds[0]==Vm(0)->id && Vm(0)->id && !owner->animationIds[2]);
    assert(MasterCounter()==8 && gate.flags==expectedFlags && gate.unknown080==expectedScore);
    assert(g_MainRuntime.criticalDepth[9]==0);++transitionCalls;::operator delete(transition);
}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for(int which=4;which<=5;++which)for(int locked=0;locked<2;++locked)
    {Run(which,locked!=0,59,3,1,false);Run(which,locked!=0,60,0x23,1,true);Run(which,locked!=0,59,3,0,true);Run(which,locked!=0,60,0x20,1,false);}
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);return 0;
}
