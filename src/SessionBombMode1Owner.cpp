#include "SessionBombAction.hpp"
#include "SessionBombMode1Records.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryDamageAreas.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionHostLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "AnimationVmEvents.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AngleMath.hpp"
#include "MainRuntime.hpp"
#include <stdlib.h>
#include <string.h>
#include <new>

void __stdcall SetSecondaryContactGraceTime(int frame);
int __stdcall SweepSessionOwner43c4Circles(SessionVmOwner43c4View *owner);

namespace
{
__forceinline void EndMode1Transition()
{
    SceneTransitionView *transition=new SceneTransitionView;
    if(transition)
    {
        memset(transition,0,sizeof(*transition));
        transition->flags|=2u;
        InitializeSceneTransition(transition,1,8,6,6,0,70);
    }
}
}

int __stdcall StartSessionBombMode1(SessionVmOwner43c4View *owner)
{
    SecondaryReferenceStateView *reference=reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    fields.value514=32.0f;
    fields.value518=10.0f;
    const CameraVector *position=&fields.position;
    fields.position=reference->position;
    QueueMenuSound(0x33);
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
    ++*reinterpret_cast<unsigned int *>(g_SecondaryMaster->unknown010+4);
    if(owner->data)
    {
        free(owner->data);
        owner->data=NULL;
    }
    owner->data=malloc(8*sizeof(SessionBombMode1Record));
    memset(owner->data,0,8*sizeof(SessionBombMode1Record));
    SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(
        static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile);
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
    file->BindScript(vm,1);
    AnimationVmId id=PublishSceneVmPrimaryBack(vm);
    if(g_MainRuntime.flags&0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    owner->animationIds[2]=id.value;
    return 0;
}

int __stdcall UpdateSessionBombMode1(SessionVmOwner43c4View *owner)
{
    SetSecondaryContactGraceTime(40);
    int frame=owner->firstTime.current;
    SessionBombMode1Record *records=static_cast<SessionBombMode1Record *>(owner->data);
    if(frame>=200)
    {
        SessionBombMode1Record *record=records;
        for(int remaining=8;remaining;--remaining,++record)
            FinishSessionBombMode1Record(record);
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[2]),1);
        if(owner->data)
        {
            free(owner->data);
            owner->data=NULL;
        }
        EndMode1Transition();
        return -1;
    }
    if(frame!=owner->firstTime.previous && frame==0)
    {
        float angle=NormalizeAngle(0.0f);
        SessionBombMode1Record *record=records;
        for(int index=0;index<8;++index,++record)
        {
            InitializeSessionBombMode1Record(record,&reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position,index);
            record->motion.flags|=1;
            record->motion.radius=0.0f;
            record->motion.angle=NormalizeAngle(NormalizeAngle(angle));
            record->motion.radialVelocity=0.04908738657832146f;
            record->area->limit=300;
            angle=NormalizeAngle(static_cast<float>(angle+static_cast<double>(0.7853981852531433f)));
        }
    }
    SessionBombMode1Record *record=records;
    for(int remaining=8;remaining;--remaining,++record)
    {
        if(record->enabled)
        {
            UpdateSessionBombMode1Record(record);
            SecondaryDamageAreaView *area=record->area;
            if(area->accumulated<300)
                area->motion.position=record->motion.position;
            else
            {
                FinishSessionBombMode1Record(record);
                QueuePositionedSound(0x1c,record->motion.position.x);
                EndMode1Transition();
            }
        }
    }
    SweepSessionOwner43c4Circles(owner);
    return 0;
}

int __stdcall EnterSessionOwner43c4Selection(SessionVmOwner43c4View *owner)
{
    SessionBombMode1Record *record=static_cast<SessionBombMode1Record *>(owner->data);
    for(int remaining=8;remaining;--remaining,++record)
        FinishSessionBombMode1Record(record);
    SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[2]),1);
    if(owner->data)
    {
        free(owner->data);
        owner->data=NULL;
    }
    EndMode1Transition();
    owner->selectionGate=0;
    return 0;
}
