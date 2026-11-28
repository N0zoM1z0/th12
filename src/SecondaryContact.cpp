#include "SecondaryContact.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageSceneObjects.hpp"
#include "SessionLowerCleanup.hpp"

void __stdcall EnterSecondaryContactState(SecondaryActorReferencesView *view)
{
    SecondaryContactOwnerView *self=reinterpret_cast<SecondaryContactOwnerView *>(view);
    self->state=4;
    AnimationFileView *file=g_SecondaryActorFiles->file;
    CameraVector position;
    position.x=static_cast<float>(self->position.x+32.0+192.0);
    position.y=static_cast<float>(self->position.y+16.0);
    position.z=self->position.z;
    AnimationVmId id=CreateSceneAnimationVmId(file,79,0,NULL,0);
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,id));
    if(vm) vm->offset=position;
    for(int i=0;i<32;++i)
    {
        id=CreateSceneAnimationVmId(g_SecondaryActorFiles->file,80,0,NULL,0);
        vm=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,id));
        if(vm) vm->offset=position;
    }
    self->contactTime.SetFrame(-1);
    if(g_SecondaryDialogueSession &&
        !(reinterpret_cast<SecondaryContactDialogueView *>(g_SecondaryDialogueSession)->flags&0x200))
        QueueMenuSound(2);

    // The second timer receives value6, unlike the first timer's member reset.
    SceneVmTimer &time=self->graceTime;
    if(!(time.flags&1))
    {
        time.fraction=0.0f;time.current=0;time.previous=-999999;
        time.scale=&g_AnimationTimeScale;time.flags|=1;
    }
    time.current=6;time.fraction=6.0f;time.previous=5;
    self->file->BindScript(&self->vm,0);

    SecondaryContactDistortionView *gate=reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate);
    unsigned int flags=gate->flags;
    if(flags&1)
    {
        if(gate->elapsedFrames>=60)
        {
            gate->unknown080=0;
            gate->flags=flags&~0x22u;
            return;
        }
        if(static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4)->selectionGate)
            gate->flags=flags|0x20u;
    }
}
