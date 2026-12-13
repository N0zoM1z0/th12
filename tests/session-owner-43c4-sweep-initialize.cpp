#include "SessionOwner43c4Sweep.hpp"
#include "StageSceneMeshConstruction.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionHostLifetime.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"
#include "VmBindings.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
float g_AnimationTimeScale=1.0f;
RenderBatchView *g_RenderBatch;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryMasterView *g_SecondaryMaster;
StageDistortionGateView *g_StageDistortionGate;
void *g_SessionOwner43c4,*g_SessionOwner43e4;
namespace
{
union { double align; unsigned char bytes[sizeof(SceneVmRegistryView)]; } registry;
union { double align; unsigned char bytes[sizeof(SecondaryContactOwnerView)]; } reference;
union { double align; unsigned char bytes[sizeof(SecondaryMasterView)]; } master;
union { double align; unsigned char bytes[sizeof(SessionVmOwner43c4View)]; } ownerStorage;
union { double align; unsigned char bytes[sizeof(SessionHostStorageView)]; } hostStorage;
union { double align; unsigned char bytes[sizeof(SceneAnimationVmView)]; } vms[5];
SecondaryContactDistortionView gate;
SceneAnimationFileView file;
SessionVmOwner43c4View *owner;
SessionOwner43c4SweepFields *fields;
SecondaryContactOwnerView *ref;
int effectCalls,rowCalls,soundCalls,allocateCalls,bindCalls,transitionCalls;
unsigned int expectedGate,expectedScore;
SceneAnimationVmView *Vm(int i){return reinterpret_cast<SceneAnimationVmView *>(vms[i].bytes);}
unsigned int &MasterCounter(){return *reinterpret_cast<unsigned int *>(g_SecondaryMaster->unknown010+4);}
void Run(bool locked,int elapsed,int selection,unsigned int flags)
{
    memset(&registry,0,sizeof(registry));memset(&reference,0,sizeof(reference));
    memset(&master,0,sizeof(master));memset(&ownerStorage,0,sizeof(ownerStorage));
    memset(&hostStorage,0,sizeof(hostStorage));memset(vms,0,sizeof(vms));
    memset(&gate,0,sizeof(gate));memset(&file,0,sizeof(file));
    owner=reinterpret_cast<SessionVmOwner43c4View *>(ownerStorage.bytes);
    fields=reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    ref=reinterpret_cast<SecondaryContactOwnerView *>(reference.bytes);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(ref);
    g_SecondaryMaster=reinterpret_cast<SecondaryMasterView *>(master.bytes);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry.bytes);
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    g_SessionOwner43c4=owner;g_SessionOwner43e4=hostStorage.bytes;
    reinterpret_cast<SessionHostStorageView *>(hostStorage.bytes)->attachedFile=&file;
    g_MainRuntime.flags=locked?0x8000:0;StageMeshRuntime().enabled=1;
    StageMeshRuntime().animationFile=&file;
    gate.elapsedFrames=elapsed;gate.flags=flags;gate.unknown080=123;
    expectedGate=flags;expectedScore=123;
    if(flags&1){if(elapsed>=60){expectedGate&=~0x22u;expectedScore=0;}else if(selection)expectedGate|=0x20;}
    owner->selectionGate=selection;ref->position.x=20;ref->position.y=100;ref->position.z=3;
    MasterCounter()=7;
    effectCalls=rowCalls=soundCalls=allocateCalls=bindCalls=transitionCalls=0;
    // Existing mesh destructor must mark the retained row for release.
    AnimationVmId oldId=PublishSceneVmPrimaryBack(Vm(0));
    VmBindingBlockView *old=static_cast<VmBindingBlockView *>(::operator new(sizeof(VmBindingBlockView)));
    memset(old,0,sizeof(*old));old->count=2;old->ids=static_cast<unsigned int *>(malloc(8));old->ids[0]=oldId.value;
    owner->bindings=old;
    assert(InitializeSessionOwner43c4Sweep(owner)==0);
    assert(effectCalls==1 && rowCalls==3 && soundCalls==1 && allocateCalls==1 && bindCalls==1 && transitionCalls==1);
    assert(fields->value514==32 && fields->value518==10 && owner->animationIds[0]==77);
    assert((Vm(0)->flags.value&0x10000000)!=0);
    StageMeshView *mesh=fields->mesh;
    assert(mesh->rows==4 && mesh->columns==17);
    for(int i=0;i<17;++i)
    {
        unsigned int color=i==16?0xffffffffu:0xff000080u;
        assert(mesh->vertices[i+17].color==color && mesh->vertices[i+34].color==color);
        assert(mesh->vertices[i].color==0xffffffffu && mesh->vertices[i+51].color==0xffffffffu);
        assert(mesh->positions[i].x==149.0f && mesh->positions[i].y==16.0f+28.0f*i);
    }
    assert(ref->graceTime.current==200 && ref->graceTime.previous==199 && ref->graceTime.fraction==200);
    assert(gate.flags==expectedGate && gate.unknown080==expectedScore && MasterCounter()==9);
    assert(!memcmp(&fields->position,&ref->position,sizeof(CameraVector)));
    assert(owner->animationIds[2]==Vm(4)->id && Vm(4)->id!=0 && file.unknown130==1);
    assert(g_MainRuntime.criticalDepth[9]==0);
    delete owner->bindings;owner->bindings=NULL;
    for(int i=1;i<=3;++i){free(Vm(i)->generatedVertices);Vm(i)->generatedVertices=NULL;}
}
}
AnimationVmId __stdcall CreateSecondaryRetainedEffect(int type,const void *position)
{
    assert(type==4 && position==&ref->position && fields->value514==32 && fields->value518==10);
    assert(owner->bindings!=NULL && !effectCalls);++effectCalls;return AnimationVmId(77);
}
AnimationVmId __stdcall CreateSceneAnimationVmId(void *source,int script,int layer,const CameraVector *position,unsigned int flags)
{
    assert(source==&file && script==0x51 && layer==0x1c && !position && !flags);
    assert(effectCalls==1 && (Vm(0)->flags.value&0x10000000)!=0 && rowCalls<3);
    return PublishSceneVmPrimaryBack(Vm(++rowCalls));
}
void __stdcall QueuePositionedSound(int sound,float x)
{
    assert(sound==0x33 && x==20 && MasterCounter()==9 && ref->graceTime.current==200);
    assert(gate.flags==expectedGate && gate.unknown080==expectedScore);++soundCalls;
}
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm()
{
    assert(soundCalls==1 && file.unknown130==1);
    assert(g_MainRuntime.criticalDepth[9]==((g_MainRuntime.flags&0x8000)?1:0));
    ++allocateCalls;return Vm(4);
}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm,int script)
{
    assert(this==&file && vm==Vm(4) && script==1 && allocateCalls==1);
    assert(vm->layer==23 && (vm->flags2&1));
    assert(vm->offset.x==244 && vm->offset.y==116 && vm->offset.z==3);++bindCalls;
}
void __stdcall InitializeSceneTransition(SceneTransitionView *transition,int kind,int duration,int a,int b,int c,int priority)
{
    assert(transition->flags==2 && kind==8 && duration==2 && a==60 && b==240 && c==30 && priority==70);
    assert(owner->animationIds[2]==Vm(4)->id && Vm(4)->id!=0 && bindCalls==1);
    assert(g_MainRuntime.criticalDepth[9]==0);++transitionCalls;::operator delete(transition);
}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for(int locked=0;locked<2;++locked){Run(locked!=0,59,1,3);Run(locked!=0,60,1,0x23);Run(locked!=0,59,0,3);Run(locked!=0,60,1,0x20);}
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);return 0;
}
