#include "ReplayEndMenu.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "RuntimeSceneOwners.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundQueue.hpp"
#include "MainRuntime.hpp"

void __cdecl StopSessionSoundEffects();
extern const char g_ReplayEndMenuPauseCommand[]="Pause";

namespace
{
struct ReplayMenuRuntimeView
{
    unsigned char unknown000[0x588];
    void *animationFile;
};
struct ReplayMenuSourceView
{
    unsigned char unknown000[0x6d44];
    void *animationFile;
};
typedef char ReplayMenuSourceLayout[(
    offsetof(ReplayMenuRuntimeView,animationFile)==0x588 &&
    offsetof(ReplayMenuSourceView,animationFile)==0x6d44)?1:-1];
}

AnimationVmId __stdcall CreateReplayMenuAnimation(void *owner,int script)
{
    if(g_MainRuntime.flags&0x8000u)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    SceneAnimationFileView *file=static_cast<SceneAnimationFileView *>(owner);
    ++file->unknown130;
    SceneAnimationVmView *vm=AllocateSceneAnimationVm();
    vm->flags2|=1u;
    CameraVector zero={0.0f,0.0f,0.0f};
    vm->offset=zero;
    file->BindScript(vm,script);
    AnimationVmId id(PublishSceneVmSecondaryBack(vm).value);
    if(g_MainRuntime.flags&0x8000u)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

void __cdecl ShowReplayEndMenu()
{
    SessionReplayOwnerView *self=static_cast<SessionReplayOwnerView *>(g_SessionOwner4510);
    ReplayEndMenuFieldsView &fields=*reinterpret_cast<ReplayEndMenuFieldsView *>(self);
    self->unknown004=2;
    self->firstTime.SetFrame(-1);
    self->secondTime.SetFrame(-1);
    reinterpret_cast<RuntimeSessionUpdateView *>(g_SecondaryDialogueSession)->flags|=0x10u;
    fields.backgroundId=CreateReplayMenuAnimation(
        reinterpret_cast<ReplayMenuRuntimeView *>(&g_MainRuntime)->animationFile,0x4b);
    PrepareReplayMenuAnimation(fields.backgroundId);
    void *file=reinterpret_cast<ReplayMenuSourceView *>(g_SessionOwner43e4)->animationFile;
    fields.animationFile=file;
    fields.menuId=CreateReplayMenuAnimation(file,0x68);
    SignalSecondaryAnimationEvent(fields.menuId,3);
    StopSessionSoundEffects();
    EnqueueSoundCommand(&g_SoundManagerQueue,6,0,g_ReplayEndMenuPauseCommand);
    fields.savedTimeScale=g_AnimationTimeScale;
    g_AnimationTimeScale=1.0f;
    fields.savedLoading=g_RuntimeSceneLoading;
    g_RuntimeSceneLoading=0;
}
