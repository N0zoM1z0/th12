#include "SessionBombAction.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionHostLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <string.h>

namespace
{
__forceinline void ApplyModeStartupGate()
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
__forceinline AnimationVmId PublishPositionedModeVm(SceneAnimationFileView *file,int script,const CameraVector *position)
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
}

int __stdcall StartSessionBombMode4(SessionVmOwner43c4View *owner)
{
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    fields.value514=32.0f;
    SecondaryContactOwnerView *reference=reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences);
    fields.value518=10.0f;
    CameraVector *position=&fields.position;
    *position=reference->position;
    QueueMenuSound(0x33);
    owner->animationIds[0]=CreateSceneAnimationVmId(reference->file,0x13,23,NULL,0).value;
    ApplyModeStartupGate();
    ++*reinterpret_cast<unsigned int *>(g_SecondaryMaster->unknown010+4);
    SceneTransitionView *transition=new SceneTransitionView;
    if(transition)
    {
        memset(transition,0,sizeof(*transition));
        transition->flags|=2u;
        InitializeSceneTransition(transition,8,2,180,60,1,70);
    }
    SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile);
    owner->animationIds[2]=PublishPositionedModeVm(file,1,position).value;
    return 0;
}

int __stdcall StartSessionBombMode5(SessionVmOwner43c4View *owner)
{
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    fields.value514=32.0f;
    SecondaryContactOwnerView *reference=reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences);
    fields.value518=10.0f;
    CameraVector *position=&fields.position;
    *position=reference->position;
    QueueMenuSound(0x1f);
    owner->animationIds[0]=PublishPositionedModeVm(reference->file,0x15,position).value;
    ApplyModeStartupGate();
    ++*reinterpret_cast<unsigned int *>(g_SecondaryMaster->unknown010+4);
    SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile);
    owner->animationIds[2]=PublishPositionedModeVm(file,1,position).value;
    return 0;
}
