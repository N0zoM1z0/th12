#include "SessionBombAction.hpp"
#include "SessionBombMode2Sweep.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SessionRectangleSweepWrappers.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionHostLifetime.hpp"
#include "SecondaryActorServices.hpp"
#include "AnimationVmEvents.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include <string.h>
#include <new>

void __stdcall SetSecondaryContactGraceTime(int frame);

namespace
{
struct BombMovementFields
{
    unsigned char unknown000[0x825c];
    float scale;
};
struct BombOverlayColorFields
{
    unsigned char unknown000[0x27c];
    unsigned int alphaTarget;
};
__forceinline void UpdateModeGate()
{
    SecondaryContactDistortionView *gate=reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate);
    unsigned int flags=gate->flags;
    if(flags&1)
    {
        if(gate->elapsedFrames>=60)
        {
            gate->unknown080=0;
            gate->flags=flags&~0x22u;
        }
        else if(static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4)->selectionGate)
            gate->flags=flags|0x20u;
    }
}
__forceinline AnimationVmId PublishModeOverlay(SceneAnimationFileView *file,int script,const CameraVector *position)
{
    if(g_MainRuntime.flags&0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm=AllocateSceneAnimationVm();
    vm->flags2|=1;
    vm->layer=23;
    if(position)
    {
        vm->offset.x=static_cast<float>(position->x+32.0+192.0);
        vm->offset.y=static_cast<float>(position->y+16.0);
        vm->offset.z=position->z;
    }
    else
    {
        CameraVector zero={0,0,0};
        vm->offset=zero;
    }
    file->BindScript(vm,script);
    AnimationVmId id=PublishSceneVmPrimaryBack(vm);
    if(g_MainRuntime.flags&0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
__forceinline void IncrementBombMaster()
{
    ++*reinterpret_cast<unsigned int *>(g_SecondaryMaster->unknown010+4);
}
__forceinline void CreateModeTransition(int duration,int value1)
{
    SceneTransitionView *transition=new SceneTransitionView;
    if(transition)
    {
        memset(transition,0,sizeof(*transition));
        transition->flags|=2u;
        InitializeSceneTransition(transition,8,duration,60,value1,30,70);
    }
}
}

int __stdcall StartSessionBombMode2(SessionVmOwner43c4View *owner)
{
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    fields.value514=32.0f;
    SecondaryContactOwnerView *reference=reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences);
    fields.value518=10.0f;
    CameraVector *position=&fields.position;
    *position=reference->position;
    QueueMenuSound(0x33);
    owner->animationIds[0]=PublishModeOverlay(reference->file,0x10,position).value;
    UpdateModeGate();
    SetSecondaryContactGraceTime(120);
    IncrementBombMaster();
    CreateModeTransition(3,240);
    SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile);
    owner->animationIds[2]=PublishModeOverlay(file,1,position).value;
    RenderBatchView *renderer=g_RenderBatch;
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer,AnimationVmId(owner->animationIds[2])));
    if(!vm) owner->animationIds[2]=0;
    // Native dereferences after clearing a missing id. Retain that contract;
    // successful publication is the caller's invariant, not a null fallback.
    reinterpret_cast<unsigned char *>(&vm->color)[3]=0xe0;
    vm=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(renderer,AnimationVmId(owner->animationIds[2])));
    if(!vm) owner->animationIds[2]=0;
    reinterpret_cast<BombOverlayColorFields *>(vm)->alphaTarget=0xe0;
    return 0;
}

int __stdcall StartSessionBombMode3(SessionVmOwner43c4View *owner)
{
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    fields.value514=32.0f;
    SecondaryContactOwnerView *reference=reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences);
    fields.value518=10.0f;
    CameraVector *position=&fields.position;
    *position=reference->position;
    QueueMenuSound(0x33);
    owner->animationIds[0]=CreateSceneAnimationVmId(reference->file,0x18,23,NULL,0).value;
    UpdateModeGate();
    IncrementBombMaster();
    CreateModeTransition(2,120);
    SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile);
    owner->animationIds[2]=PublishModeOverlay(file,1,position).value;
    return 0;
}

int __stdcall UpdateSessionBombMode2(SessionVmOwner43c4View *owner)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch,AnimationVmId(owner->animationIds[0])));
    if(!vm) owner->animationIds[0]=0;
    SetSecondaryContactGraceTime(40);
    if(!vm)
    {
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[2]),1);
        return -1;
    }
    if(owner->firstTime.current>300)
    {
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[0]),1);
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[2]),1);
        reinterpret_cast<BombMovementFields *>(g_SecondaryActorReferences)->scale=1.0f;
        return -1;
    }
    SecondaryContactOwnerView *reference=reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences);
    reinterpret_cast<BombMovementFields *>(reference)->scale=0.2f;
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    fields.position=reference->position;
    PositionSecondaryAnimationById(&owner->animationIds[0],&fields.position);
    SweepSessionBombMode2(owner);
    return 0;
}

int __stdcall UpdateSessionBombMode3(SessionVmOwner43c4View *owner)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch,AnimationVmId(owner->animationIds[0])));
    if(!vm) owner->animationIds[0]=0;
    SetSecondaryContactGraceTime(40);
    if(!vm) return -1;
    if(owner->firstTime.current>=160)
    {
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[0]),1);
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[2]),1);
        owner->animationIds[0]=0;
        return 0;
    }
    SweepSessionExpandingRectangle(owner);
    reinterpret_cast<SessionOwner43c4SweepFields *>(owner)->value514=vm->scaleY;
    return 0;
}
