#include "SessionBombMode1Records.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryDamageAreas.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageSceneObjects.hpp"
#include "StageTimerFrame.hpp"
#include "MainRuntime.hpp"

void __stdcall InitializeSessionBombMode1Record(SessionBombMode1Record *record,const CameraVector *origin,int index)
{
    record->motion.velocity=*origin;
    SecondaryContactOwnerView *reference=reinterpret_cast<SecondaryContactOwnerView *>(g_SecondaryActorReferences);
    SceneAnimationFileView *file=reference->file;
    const CameraVector *position=&record->motion.position;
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
    file->BindScript(vm,0x18);
    AnimationVmId id=PublishSceneVmPrimaryBack(vm);
    if(g_MainRuntime.flags&0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    record->animationId=id.value;
    record->enabled=1;
    AssignStageTimerFrame(&record->time,0);
    record->index=index;
    record->area=CreateSecondaryCircularDamage(g_SecondaryActorReferences,position,56.0f,0.0f,9999,10);
}

void __stdcall FinishSessionBombMode1Record(SessionBombMode1Record *record)
{
    if(record->animationId)
    {
        const CameraVector *position=&record->motion.position;
        QueuePositionedSound(0x1c,position->x);
        CleanupSessionActorRecordsInCircle(position,128.0f,
            ~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u,1);
        ApplyAreaToSessionObjects(position,128.0f,
            (~reinterpret_cast<SecondaryContactDistortionView *>(g_StageDistortionGate)->flags&1u)|2u,1);
        CreateSecondaryCircularDamage(g_SecondaryActorReferences,position,64.0f,8.0f,11,60);
    }
    SignalSecondaryAnimationEvent(AnimationVmId(record->animationId),1);
    record->animationId=0;
    record->enabled=0;
    if(record->area) record->area->flags&=~1u;
    record->area=NULL;
}
