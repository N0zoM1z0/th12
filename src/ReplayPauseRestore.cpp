#include "ReplayEndMenu.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "RuntimeSceneOwners.hpp"
#include "StageSceneLifecycle.hpp"
#include "SoundQueue.hpp"

void __cdecl ResumeSessionSoundEffects();
extern const char g_ReplayMenuResumeCommand[];

void SessionReplayOwnerView::RestorePausedSession()
{
    reinterpret_cast<RuntimeSessionUpdateView *>(g_SecondaryDialogueSession)->flags&=~0x10u;
    ResumeSessionSoundEffects();
    EnqueueSoundCommand(&g_SoundManagerQueue,7,0,g_ReplayMenuResumeCommand);
    ReplayEndMenuFieldsView &fields=*reinterpret_cast<ReplayEndMenuFieldsView *>(this);
    g_AnimationTimeScale=fields.savedTimeScale;
    g_RuntimeSceneLoading=fields.savedLoading;
}
