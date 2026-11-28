#include "SecondaryActorEnding.hpp"
#include "SecondaryItemFactory.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"

int __stdcall EndSecondaryActor(SecondaryActorConstructionView *self)
{
    SecondaryActorEndingSettings *settings=reinterpret_cast<SecondaryActorEndingSettings *>(self->state.unknown1678);
    if(settings->sound>=0) QueuePositionedSound(settings->sound,self->state.world.position.x);
    int script=settings->script;
    if(script>=0)
    {
        AnimationFileView **files=&g_SecondaryMaster->actorFile;
        SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(files[settings->fileIndex]);
        const CameraVector *position=&self->state.world.position;
        if(g_MainRuntime.flags&0x8000)
        {
            EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
            ++g_MainRuntime.criticalDepth[9];
        }
        ++file->unknown130;
        SceneAnimationVmView *vm=AllocateSceneAnimationVm();
        vm->flags2|=1;
        vm->layer=4;
        if(!position) vm->offset.x=vm->offset.y=vm->offset.z=0;
        else
        {
            vm->offset.x=static_cast<float>(position->x+32.0+192.0);
            vm->offset.y=static_cast<float>(position->y+16.0);
            vm->offset.z=position->z;
        }
        file->BindScript(vm,script);
        PublishSceneVmPrimaryBack(vm);
        if(g_MainRuntime.flags&0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
            --g_MainRuntime.criticalDepth[9];
        }
    }
    SecondaryDropDistributionView *drops=reinterpret_cast<SecondaryDropDistributionView *>(&self->state.effect);
    if(drops->primaryType)
        CreateSecondaryItem(drops->primaryType,&self->state.world.position,-1.57079632679489661923f,2.2f);
    DistributeSecondaryDrops(drops,&self->state.world.position);
    drops->primaryType=0;
    if(self->unknown103c)
        reinterpret_cast<SecondaryActorEndingHook>(self->unknown103c)(self);
    return 1;
}
