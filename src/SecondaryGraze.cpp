#include "SecondaryGraze.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"

void __stdcall RegisterSecondaryGraze(const CameraVector *position)
{
    SecondaryGrazeSettingsView *settings=reinterpret_cast<SecondaryGrazeSettingsView *>(&g_SessionSettings);
    if(settings->count<99999999) ++settings->count;
    settings->value=static_cast<int>(static_cast<unsigned int>(settings->value)+100u);
    if(settings->value>settings->limit) settings->value=settings->limit;

    SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
    if(g_MainRuntime.flags&0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm=AllocateSceneAnimationVm();
    vm->flags2|=1;
    vm->layer=23;
    if(!position)
    {
        CameraVector origin={0,0,0};
        vm->offset=origin;
    }
    else
    {
        vm->offset.x=static_cast<float>(position->x+32.0+192.0);
        vm->offset.y=static_cast<float>(position->y+16.0);
        vm->offset.z=position->z;
    }
    file->BindScript(vm,144);
    PublishSceneVmPrimaryBack(vm);
    if(g_MainRuntime.flags&0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    QueuePositionedSound(44,position->x);
}
