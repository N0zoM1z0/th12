#include "ReplayPauseMenu.hpp"
#include "ReplayMenuCapture.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "RuntimeSceneOwners.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include "InputBackend.hpp"
#include "StageSceneLifecycle.hpp"
#include "StageTween.hpp"

void __cdecl StopSessionSoundEffects();
int __cdecl IsSecondaryDialogueStateFlag2Set();

namespace
{
struct PauseMenuRuntimeView
{
    unsigned char unknown000[0x588];
    void *animationFile;
};
struct PauseMenuSourceView
{
    unsigned char unknown000[0x6d44];
    void *animationFile;
};
struct PauseMenuSessionView
{
    unsigned char unknown000[0x74];
    int selector;
};
typedef char PauseMenuSourceLayout[(
    offsetof(PauseMenuRuntimeView,animationFile)==0x588 &&
    offsetof(PauseMenuSourceView,animationFile)==0x6d44 &&
    offsetof(PauseMenuSessionView,selector)==0x74)?1:-1];
}

void SessionReplayOwnerView::OpenPauseMenu()
{
    ReplayEndMenuFieldsView &fields=*reinterpret_cast<ReplayEndMenuFieldsView *>(this);
    unknown004=1;
    firstTime.SetFrame(-1);
    secondTime.SetFrame(-1);
    reinterpret_cast<RuntimeSessionUpdateView *>(g_SecondaryDialogueSession)->flags|=0x10u;
    fields.backgroundId=CreateReplayMenuAnimation(
        reinterpret_cast<PauseMenuRuntimeView *>(&g_MainRuntime)->animationFile,0x4b);
    PrepareReplayMenuAnimation(fields.backgroundId);
    void *file=reinterpret_cast<PauseMenuSourceView *>(g_SessionOwner43e4)->animationFile;
    fields.animationFile=file;
    if(reinterpret_cast<PauseMenuSessionView *>(g_SecondaryDialogueSession)->selector)
        fields.menuId=CreateReplayMenuAnimation(file,0x67);
    else fields.menuId=CreateReplayMenuAnimation(file,0x66);
    SignalSecondaryAnimationEvent(fields.menuId,3);
    StopSessionSoundEffects();
    QueueMenuSound(14);
    EnqueueSoundCommand(&g_SoundManagerQueue,6,0,g_ReplayEndMenuPauseCommand);
    fields.savedTimeScale=g_AnimationTimeScale;
    g_AnimationTimeScale=1.0f;
    fields.savedLoading=g_RuntimeSceneLoading;
    g_RuntimeSceneLoading=0;
}

int SessionReplayOwnerView::UpdateReplayMenu()
{
    switch(unknown004)
    {
    case 0:
        if(!(g_StageResourceFlags&0x20u) &&
            ((g_InputState.pressed&0x100u) || (g_MainRuntime.flags&0x10u)) &&
            IsSecondaryDialogueStateFlag2Set() &&
            reinterpret_cast<RuntimeSessionUpdateView *>(g_SecondaryDialogueSession)->time.current>=30)
            OpenPauseMenu();
        break;
    case 1:case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:case 10:case 11:
        UpdateReplayMenuModes1To11(this);break;
    case 12:case 13:case 14:case 15:case 16:case 17:case 18:case 19:
        UpdateReplayMenuModes12To19(this);break;
    case 20:case 21:case 22:case 23:case 24:case 25:case 26:
        UpdateReplayMenuModes20To26(this);break;
    }
    AdvanceStageTimer(&firstTime);
    AdvanceStageTimer(&secondTime);
    return 1;
}

int __fastcall SessionReplayOwnerUpdateCallback(void *context)
{
    return static_cast<SessionReplayOwnerView *>(context)->UpdateReplayMenu();
}
