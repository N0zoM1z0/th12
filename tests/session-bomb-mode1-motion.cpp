#include "SessionBombMode1Records.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryInstructionPresentation.hpp"
#include "SceneAnimationVm.hpp"
#include "StageSceneObjects.hpp"
#include "AngleMath.hpp"
#include <assert.h>
#include <string.h>
#include <math.h>

float g_AnimationTimeScale=1.0f;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryMasterView *g_SecondaryMaster;
RenderBatchView *g_RenderBatch;
RandomStateView g_TextRandomState;
namespace
{
SecondaryReferenceStateView reference;
union {double align;unsigned char bytes[sizeof(SecondaryMasterView)];} masterStorage;
union {double align;unsigned char bytes[sizeof(SecondaryActorConstructionView)];} actorStorage;
union {double align;unsigned char bytes[sizeof(SceneVmRegistryView)];} registry;
union {double align;unsigned char bytes[sizeof(SceneAnimationVmView)];} vmStorage;
SecondaryMasterActorNodeView node;
SessionBombMode1Record record;
SceneAnimationVmView *Vm(){return reinterpret_cast<SceneAnimationVmView *>(vmStorage.bytes);}
SecondaryActorConstructionView *Actor(){return reinterpret_cast<SecondaryActorConstructionView *>(actorStorage.bytes);}
bool Near(float a,float b,float tolerance=0.011f){return fabs(a-b)<tolerance;}
void Reset(int frame,int previous)
{
    memset(&record,0,sizeof(record));memset(&reference,0,sizeof(reference));
    memset(&masterStorage,0,sizeof(masterStorage));memset(&actorStorage,0,sizeof(actorStorage));
    memset(&registry,0,sizeof(registry));memset(&vmStorage,0,sizeof(vmStorage));
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(&reference);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry.bytes);
    g_SecondaryMaster=NULL;
    reference.position.x=20;reference.position.y=100;reference.position.z=3;
    record.animationId=42;Vm()->id=42;Vm()->updateNode.vm=Vm();
    reinterpret_cast<SceneVmRegistryView *>(registry.bytes)->first=&Vm()->updateNode;
    record.time.current=frame;record.time.previous=previous;record.time.fraction=static_cast<float>(frame);
    record.time.scale=&g_AnimationTimeScale;record.time.flags=1;
    record.index=2;record.motion.position.y=100;record.motion.position.z=3;
}
void CheckStep(int frame,CameraVector before)
{
    assert(UpdateSessionBombMode1Record(&record)==frame+1);
    assert(record.time.previous==frame && record.time.current==frame+1);
    assert(Near(record.displacement.x,record.motion.position.x-before.x));
    assert(Near(record.displacement.y,record.motion.position.y-before.y));
    assert(Near(record.displacement.z,record.motion.position.z-before.z));
    assert(Near(Vm()->offset.x,record.motion.position.x+224));
    assert(Near(Vm()->offset.y,record.motion.position.y+16));
    assert(Vm()->offset.z==record.motion.position.z);
}
void SelectTarget(float x,float y)
{
    g_SecondaryMaster=reinterpret_cast<SecondaryMasterView *>(masterStorage.bytes);
    node.actor=reinterpret_cast<SecondaryActorDeleteView *>(Actor());node.next=NULL;
    g_SecondaryMaster->first=&node;
    Actor()->state.world.position.x=x;Actor()->state.world.position.y=y;
}
void Run()
{
    Reset(89,88);record.motion.flags=1;record.motion.radius=10;record.motion.angle=0;
    CheckStep(89,record.motion.position);
    assert(record.motion.radius==11 && Near(record.motion.angle,0.104719758f));
    assert(record.motion.velocity.x==20 && record.motion.velocity.y==100 && record.motion.velocity.z==3);
    assert(Near(record.motion.position.x,20+11*cosf(record.motion.angle)));
    Reset(90,89);record.motion.flags=1;record.motion.radius=10;
    CheckStep(90,record.motion.position);assert(record.motion.radius==10 && Near(record.motion.angle,0.104719758f));
    Reset(110,109);record.motion.flags=0x13;record.displacement.x=3;record.displacement.y=4;
    CheckStep(110,record.motion.position);assert(record.motion.flags==0x10 && Near(record.motion.speed,5));
    assert(Near(record.motion.angle,atan2f(4,3)) && Near(record.motion.position.x,3));
    Reset(111,110);record.motion.speed=7.9f;SelectTarget(100,100);
    CheckStep(111,record.motion.position);assert(record.target==Actor() && record.motion.speed==8);
    Reset(111,110);record.motion.speed=1.2f;SelectTarget(-100,100);
    CheckStep(111,record.motion.position);assert(record.motion.speed==1 && record.motion.angle!=0);
    Reset(111,110);record.motion.speed=3;record.target=Actor();Actor()->state.flags=1;
    CheckStep(111,record.motion.position);assert(record.motion.speed==3 && record.motion.angle==0);
    Reset(111,110);record.motion.speed=5;record.motion.position.x=170;
    CheckStep(111,record.motion.position);assert(Near(record.motion.speed,4.5f));
    Reset(111,110);record.motion.speed=5;record.motion.position.x=0;
    CheckStep(111,record.motion.position);assert(record.motion.speed==5);
    Reset(111,111);record.motion.speed=2;SelectTarget(-100,100);
    CheckStep(111,record.motion.position);assert(!record.target && record.motion.speed==2 && record.motion.angle==0);
    Reset(111,111);record.motion.speed=2;record.animationId=0;
    Vm()->offset.x=999;assert(UpdateSessionBombMode1Record(&record)==112 && Vm()->offset.x==999);
}
}
// Unrelated camera/mesh/random helpers are retained by the presentation TU.
// The fixture exercises only its actual angle setter.
void __stdcall ApplyStagePerspectiveCamera(StagePerspectiveCameraView *){assert(false);}
VmBindingBlockView::~VmBindingBlockView(){assert(false);}
unsigned int __stdcall RandomNext32(RandomStateView *){assert(false);return 0;}
int main(){Run();return 0;}
