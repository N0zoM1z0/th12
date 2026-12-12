#include "ReplayResultMenu.hpp"
#include "ReplayPauseStates.hpp"
#include "RuntimeSessionStart.hpp"
#include "RuntimeSceneOwners.hpp"
#include "TitleNameEntry.hpp"
#include "MusicWaveRequest.hpp"
#include "SoundQueue.hpp"
#include "MainRuntime.hpp"
#include "SessionHostLifetime.hpp"

namespace
{
struct ResultMenuRuntimeFields
{
    unsigned char unknown000[0x588];
    void *animationFile;
};
struct ResultMusicHistory
{
    unsigned char unknown000[0x1e9eb];
    unsigned char heard;
};
typedef char ReplayResultLayout[(offsetof(ResultMenuRuntimeFields, animationFile) == 0x588 &&
    offsetof(ResultMusicHistory, heard) == 0x1e9eb &&
    offsetof(ReplayPauseStateFieldsView, recordingCompleted) == 0x1f4) ? 1 : -1];

__forceinline void ShowResultBackground(ReplayPauseStateFieldsView &fields,
    RuntimeSessionStartView *session)
{
    reinterpret_cast<SceneVmTimer *>(&fields.firstTime)->SetFrame(-1);
    reinterpret_cast<SceneVmTimer *>(&fields.secondTime)->SetFrame(-1);
    session->flags |= 0x10u;
    fields.backgroundId = CreateReplayMenuAnimation(
        reinterpret_cast<ResultMenuRuntimeFields *>(&g_MainRuntime)->animationFile, 0x4b);
    PrepareReplayMenuAnimation(fields.backgroundId);
    fields.animationFile = static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->attachedFile;
}
__forceinline void PlayResultMusic()
{
    QueueMusicWaveRequest(0, g_TitleResultMusicFilename);
    if (reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->settings & 0x10)
        EnqueueSoundCommand(&g_SoundManagerQueue, 4, 0, "dummy");
    EnqueueSoundCommand(&g_SoundManagerQueue, 2, 0, "dummy");
    reinterpret_cast<ResultMusicHistory *>(g_ReplayRecordingWorkspace)->heard = 1;
}
__forceinline void CaptureResultRuntime(ReplayPauseStateFieldsView &fields)
{
    fields.savedTimeScale = g_AnimationTimeScale;
    g_AnimationTimeScale = 1.0f;
    fields.savedLoading = g_RuntimeSceneLoading;
    g_RuntimeSceneLoading = 1;
}
__forceinline bool ExitResultSession(RuntimeSessionStartView *session)
{
    if (session->mode != 1) return false;
    reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode =
        (g_MainRuntime.flags & 0x2000u) ? 2 : 4;
    return true;
}
}

void __cdecl OpenReplayResultMenu()
{
    RuntimeSessionStartView *session = reinterpret_cast<RuntimeSessionStartView *>(g_SecondaryDialogueSession);
    ReplayPauseStateFieldsView &fields = *static_cast<ReplayPauseStateFieldsView *>(g_SessionOwner4510);
    if (ExitResultSession(session)) return;

    fields.mode = (g_StageResourceFlags & 0x10u) ? 21 : 13;
    ShowResultBackground(fields, session);
    StopSessionSoundEffects();
    PlayResultMusic();
    fields.recordingCompleted = 0;
    CaptureResultRuntime(fields);
}

void __cdecl OpenCompletedReplayResultMenu()
{
    RuntimeSessionStartView *session = reinterpret_cast<RuntimeSessionStartView *>(g_SecondaryDialogueSession);
    ReplayPauseStateFieldsView &fields = *static_cast<ReplayPauseStateFieldsView *>(g_SessionOwner4510);
    if (ExitResultSession(session)) return;

    fields.mode = 21;
    ShowResultBackground(fields, session);
    PlayResultMusic();
    fields.recordingCompleted = 1;
    CaptureResultRuntime(fields);
}
