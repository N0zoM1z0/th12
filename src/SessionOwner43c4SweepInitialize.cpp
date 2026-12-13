#include "SessionOwner43c4Sweep.hpp"
#include "StageSceneMeshConstruction.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionDistortion.hpp"
#include "SessionHostLifetime.hpp"
#include "StageTimerFrame.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"
#include <new>
#include <string.h>

namespace
{
__forceinline void UpdateSweepGate(SecondaryContactDistortionView *gate)
{
    unsigned int flags=gate->flags;
    if (flags&1)
    {
        if (gate->elapsedFrames>=60)
        {
            gate->unknown080=0;
            gate->flags=flags&~0x22u;
        }
        else if (static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4)->selectionGate)
            gate->flags=flags|0x20u;
    }
}
__forceinline void IncrementSweepMaster(SecondaryMasterView *master)
{
    // +14 is the counter incremented at both native gate checkpoints.
    ++*reinterpret_cast<unsigned int *>(master->unknown010+4);
}
__forceinline AnimationVmId PublishSweepOverlay(SceneAnimationFileView *file,const CameraVector *position)
{
    if (g_MainRuntime.flags&0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm=AllocateSceneAnimationVm();
    vm->flags2|=1;
    vm->layer=23;
    if (position)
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
    file->BindScript(vm,1);
    AnimationVmId id=PublishSceneVmPrimaryBack(vm);
    if (g_MainRuntime.flags&0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
}

int __stdcall InitializeSessionOwner43c4Sweep(SessionVmOwner43c4View *owner)
{
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    fields.value514=32.0f;
    fields.value518=10.0f;
    owner->animationIds[0]=CreateSecondaryRetainedEffect(4,
        &reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position).value;
    delete owner->bindings;
    owner->bindings=NULL;
    fields.mesh=new StageScriptMesh(4,17);
    SecondaryContactOwnerView *reference=reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences);
    float x=static_cast<float>(reference->position.x-95.0);
    ResetStageMesh(fields.mesh,x,0.0f,190.0f,448.0f);
    RenderVertex *vertex=fields.mesh->vertices;
    for (int index=0;index<fields.mesh->columns;++index,++vertex)
    {
        vertex[fields.mesh->columns].color=index<fields.mesh->columns-1?0xff000080u:0xffffffffu;
        vertex[fields.mesh->columns*2].color=index<fields.mesh->columns-1?0xff000080u:0xffffffffu;
    }
    SecondaryContactDistortionView *gate=reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate);
    UpdateSweepGate(gate);
    AssignStageTimerFrame(&reference->graceTime,200);
    SecondaryMasterView *master=g_SecondaryMaster;
    IncrementSweepMaster(master);
    fields.position=reference->position;
    UpdateSweepGate(gate);
    IncrementSweepMaster(master);
    QueuePositionedSound(0x33,reference->position.x);
    SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile);
    owner->animationIds[2]=PublishSweepOverlay(file,&fields.position).value;
    SceneTransitionView *transition=new SceneTransitionView;
    if (transition)
    {
        memset(transition,0,sizeof(*transition));
        transition->flags|=2u;
        InitializeSceneTransition(transition,8,2,60,240,30,70);
    }
    return 0;
}
