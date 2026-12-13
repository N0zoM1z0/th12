#include "SessionOwner43c4Sweep.hpp"
#include "SessionActorRectangleSweep.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryReferenceState.hpp"
#include "AnimationVmEvents.hpp"
#include "VmBindings.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
SecondaryMasterView *g_SecondaryMaster;
struct ReplayRecordingWorkspacePrefixView;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
int __stdcall ExecuteAnimationVm(AnimationVmView *) { assert(false); return 0; }
float g_AnimationTimeScale=1.0f;
RandomStateView g_TextRandomState;
RenderBatchView *g_RenderBatch;
SecondaryActorReferencesView *g_SecondaryActorReferences;
namespace
{
union { double align; unsigned char bytes[sizeof(AnimationBindingListsView)]; } renderer;
union { double align; unsigned char bytes[sizeof(SecondaryContactOwnerView)]; } reference;
union { double align; unsigned char bytes[sizeof(SessionVmOwner43c4View)]; } ownerStorage;
union { double align; unsigned char bytes[sizeof(SceneAnimationVmView)]; } vmStorage[5];
AnimationBindingNodeView nodes[2];
RenderVertex strips[3][6];
SceneAnimationVmView *rowVms[3];
int sweeps,events;
SessionVmOwner43c4View *owner;
SessionOwner43c4SweepFields *fields;
SecondaryContactOwnerView *ref;
SceneAnimationVmView *Vm(int i){return reinterpret_cast<SceneAnimationVmView *>(vmStorage[i].bytes);}
float &Movement(){return *reinterpret_cast<float *>(reference.bytes+0x825c);}
void __fastcall Event(AnimationEventVmView *vm,int event)
{
    assert(vm==reinterpret_cast<AnimationEventVmView *>(Vm(1)) && event==1);
    assert(owner->bindings==NULL && owner->animationIds[0]==0 && Movement()==1.0f);
    ++events;
}
float ExpectedOffset(RandomStateView &random)
{
    float unit=static_cast<float>(static_cast<double>(RandomNext32(&random))*(1.0/2147483648.0)-1.0);
    return static_cast<float>(unit*8.0);
}
void Run(bool locked)
{
    memset(&renderer,0,sizeof(renderer));memset(&reference,0,sizeof(reference));
    memset(&ownerStorage,0,sizeof(ownerStorage));memset(vmStorage,0,sizeof(vmStorage));
    memset(strips,0,sizeof(strips));
    owner=reinterpret_cast<SessionVmOwner43c4View *>(ownerStorage.bytes);
    fields=reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    ref=reinterpret_cast<SecondaryContactOwnerView *>(reference.bytes);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(ref);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer.bytes);
    AnimationBindingListsView *lists=reinterpret_cast<AnimationBindingListsView *>(renderer.bytes);
    nodes[0].vm=reinterpret_cast<AnimationBindingVmView *>(Vm(0));nodes[0].next=&nodes[1];
    nodes[1].vm=reinterpret_cast<AnimationBindingVmView *>(Vm(1));nodes[1].next=NULL;
    lists->first=nodes;Vm(0)->id=11;Vm(1)->id=12;Vm(1)->callback=Event;
    owner->animationIds[0]=11;owner->animationIds[2]=12;
    ref->position.x=20;ref->position.y=100;ref->position.z=3;
    g_MainRuntime.flags=locked?0x8000:0;g_TextRandomState.seed=0x1234;g_TextRandomState.calls=0;
    sweeps=events=0;
    StageMeshView *mesh=static_cast<StageMeshView *>(::operator new(sizeof(StageMeshView)));
    memset(mesh,0,sizeof(*mesh));mesh->rows=4;mesh->columns=3;
    mesh->ids=static_cast<unsigned int *>(calloc(4,sizeof(unsigned int)));
    mesh->rowVms=static_cast<SceneAnimationVmView **>(malloc(3*sizeof(SceneAnimationVmView *)));
    mesh->vertices=static_cast<RenderVertex *>(malloc(12*sizeof(RenderVertex)));
    mesh->positions=static_cast<CameraVector *>(malloc(12*sizeof(CameraVector)));
    for(int i=0;i<3;++i){mesh->rowVms[i]=Vm(i+2);Vm(i+2)->generatedVertices=strips[i];}
    fields->mesh=mesh;
    RandomStateView expected=g_TextRandomState;
    float offsets[6];for(int i=0;i<6;++i)offsets[i]=ExpectedOffset(expected);
    assert(UpdateSessionOwner43c4Sweep(owner)==0);
    assert(Movement()==0.5f && sweeps==1 && events==0);
    assert(ref->graceTime.current==40 && ref->graceTime.previous==39 && ref->graceTime.fraction==40);
    assert(!memcmp(&fields->position,&ref->position,sizeof(CameraVector)));
    assert(!memcmp(&Vm(0)->offset,&ref->position,sizeof(CameraVector)));
    assert(g_TextRandomState.seed==expected.seed && g_TextRandomState.calls==12);
    for(int i=0;i<3;++i)
    {
        assert(mesh->vertices[i].color==0xffffffffu && mesh->vertices[i+9].color==0xffffffffu);
        assert(mesh->vertices[i+3].color==0xff7070a0u && mesh->vertices[i+6].color==0xff7070a0u);
        assert(fabs(mesh->vertices[i+3].x-(mesh->positions[i+3].x-16+offsets[2*i]))<0.0001f);
        assert(fabs(mesh->vertices[i+6].x-(mesh->positions[i+6].x+16+offsets[2*i+1]))<0.0001f);
        assert(mesh->vertices[i+3].y==mesh->positions[i+3].y);
        assert(strips[0][i*2+1].color==0xffffffffu); // reset publishes before local jitter
    }
    lists->first=&nodes[1]; // VM disappeared, event target remains.
    assert(UpdateSessionOwner43c4Sweep(owner)==-1);
    assert(owner->bindings==NULL && owner->animationIds[0]==0 && events==1 && sweeps==1);
    assert(Vm(1)->event==1 && Movement()==1.0f && ref->graceTime.current==40);
    assert(g_MainRuntime.criticalDepth[10]==0);
}
}
int __stdcall SweepSessionOwner43c4Rectangle(SessionVmOwner43c4View *value)
{assert(value==owner && Movement()==0.5f);++sweeps;return 0;}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    Run(false);Run(true);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);return 0;
}
