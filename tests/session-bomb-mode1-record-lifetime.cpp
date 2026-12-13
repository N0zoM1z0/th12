#include "SessionBombMode1Records.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryDamageAreas.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "StageSceneObjects.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
float g_AnimationTimeScale=1.0f;
SecondaryActorReferencesView *g_SecondaryActorReferences;
RenderBatchView *g_RenderBatch;
StageDistortionGateView *g_StageDistortionGate;
namespace
{
union {double align;unsigned char bytes[sizeof(SecondaryDamageAreasView)];} reference;
union {double align;unsigned char bytes[sizeof(SceneVmRegistryView)];} registry;
union {double align;unsigned char bytes[sizeof(SceneAnimationVmView)];} vmStorage;
SceneAnimationFileView file;
SecondaryContactDistortionView gate;
SessionBombMode1Record record;
int allocations,binds,soundCalls,recordCalls,laserCalls,eventCalls;
float alternateScale=0.5f;
SceneAnimationVmView *Vm(){return reinterpret_cast<SceneAnimationVmView *>(vmStorage.bytes);}
SecondaryDamageAreasView *Areas(){return reinterpret_cast<SecondaryDamageAreasView *>(reference.bytes);}
void __fastcall ObserveEvent(AnimationEventVmView *vm,int event)
{
    assert(vm->id==record.animationId && event==1 && record.enabled==1);
    assert(record.area && (record.area->flags&1));
    assert(Areas()->records[1].flags==3 && Areas()->records[1].damage==60);
    ++eventCalls;
}
void Run(bool locked,bool initialized)
{
    memset(&reference,0,sizeof(reference));memset(&registry,0,sizeof(registry));memset(&vmStorage,0,sizeof(vmStorage));
    memset(&file,0,sizeof(file));memset(&record,0,sizeof(record));memset(&gate,0,sizeof(gate));
    g_SecondaryActorReferences=&Areas()->references;
    reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences)->file=&file;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(registry.bytes);
    g_StageDistortionGate=reinterpret_cast<StageDistortionGateView *>(&gate);
    g_MainRuntime.flags=locked?0x8000:0;
    allocations=binds=soundCalls=recordCalls=laserCalls=eventCalls=0;
    CameraVector origin={11,22,33};
    record.motion.position.x=-5;record.motion.position.y=6;record.motion.position.z=7;
    record.time.flags=initialized?0x81:0x80;record.time.scale=&alternateScale;
    record.time.current=99;record.time.previous=98;record.time.fraction=99;
    InitializeSessionBombMode1Record(&record,&origin,4);
    assert(allocations==1 && binds==1 && file.unknown130==1 && g_MainRuntime.criticalDepth[9]==0);
    assert(!memcmp(&record.motion.velocity,&origin,sizeof(origin)));
    assert(record.motion.position.x==-5 && record.motion.position.y==6 && record.motion.position.z==7);
    assert(record.enabled==1 && record.animationId==Vm()->id && record.animationId!=0 && record.index==4);
    assert(record.time.flags==0x81 && record.time.scale==(initialized?&alternateScale:&g_AnimationTimeScale));
    assert(record.time.previous==-1 && record.time.current==0 && record.time.fraction==0);
    assert(record.area==&Areas()->records[0] && record.area->flags==3);
    assert(record.area->radius==56 && record.area->scalar==0 && record.area->time.current==9999 && record.area->damage==10);
    assert(!memcmp(&record.area->motion.position,&record.motion.position,sizeof(CameraVector)));
    Vm()->callback=ObserveEvent;
    FinishSessionBombMode1Record(&record);
    assert(soundCalls==1 && recordCalls==1 && laserCalls==1 && eventCalls==1);
    assert(record.animationId==0 && !record.enabled && !record.area);
    assert(Areas()->records[0].flags==2 && Areas()->records[1].flags==3);
    assert(Areas()->records[1].radius==64 && Areas()->records[1].scalar==8 && Areas()->records[1].time.current==11);
    assert(Vm()->event==1);
    // Zero-ID record still disables its retained area without another effect.
    record.area=&Areas()->records[1];record.enabled=1;
    FinishSessionBombMode1Record(&record);
    assert(Areas()->records[1].flags==2 && !record.area && !record.enabled);
    assert(soundCalls==1 && recordCalls==1 && laserCalls==1 && eventCalls==1);
}
}
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm()
{
    assert(!allocations && file.unknown130==1 && !record.enabled);
    assert(g_MainRuntime.criticalDepth[9]==((g_MainRuntime.flags&0x8000)?1:0));
    ++allocations;return Vm();
}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm,int script)
{
    assert(this==&file && vm==Vm() && script==0x18 && vm->layer==23 && (vm->flags2&1));
    assert(vm->offset.x==219 && vm->offset.y==22 && vm->offset.z==7);++binds;
}
void __stdcall QueuePositionedSound(int sound,float pan)
{assert(sound==0x1c && pan==-5 && !recordCalls);++soundCalls;}
int __stdcall CleanupSessionActorRecordsInCircle(const CameraVector *position,float radius,int emit,int filter)
{
    assert(soundCalls==1 && position==&record.motion.position && radius==128 && emit==1 && filter==1);
    gate.flags=1;++recordCalls;return 0;
}
int __stdcall ApplyAreaToSessionObjects(const CameraVector *position,float radius,unsigned int flags,int protection)
{assert(recordCalls==1 && position==&record.motion.position && radius==128 && flags==2 && protection==1);++laserCalls;return 0;}
int __stdcall ExecuteAnimationVm(AnimationVmView *){assert(false);return 0;}
int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    for(int locked=0;locked<2;++locked)for(int initialized=0;initialized<2;++initialized)Run(locked!=0,initialized!=0);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);return 0;
}
