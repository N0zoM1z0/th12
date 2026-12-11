#include "SessionHostLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "MainRuntime.hpp"

void __stdcall UpdateSessionHostLives(void *host, int active, int fragments);
void __stdcall UpdateSessionHostBombs(void *host, int active, int fragments);

namespace
{
// Independent physical settings projection for the fields consumed here.
struct HostSuspendSettings
{
    unsigned char unknown000[12];
    int first, second, third;
    unsigned char unknown018[0x58 - 0x18];
    int lives, lifeFragments, bombs, bombFragments, difficulty;
    unsigned char unknown06c[0x84 - 0x6c];
    int continued;
};
struct HostSuspendRuntime
{
    unsigned char unknown000[0x558];
    int mode;
    unsigned char unknown55c[8];
    int displayDifficulty;
};
struct HostSuspendIds
{
    unsigned char unknown000[0x6ca4];
    unsigned int first, second;
    unsigned char unknown6cac[0x10];
    unsigned int initial;
};
typedef char HostSuspendLayout[(offsetof(HostSuspendSettings, lives) == 0x58 &&
    offsetof(HostSuspendSettings, continued) == 0x84 &&
    offsetof(HostSuspendRuntime, displayDifficulty) == 0x564 &&
    offsetof(HostSuspendIds, initial) == 0x6cbc) ? 1 : -1];

__forceinline void NotifyAndRun(SceneAnimationVmView *vm, short event)
{
    vm->Notify(event);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
}
__forceinline void BindHostScript(AnimationDocumentView *file, SceneAnimationVmView *vm, int script)
{
    reinterpret_cast<SceneAnimationFileView *>(file)->BindScript(vm, script);
}
}

void __cdecl SuspendScriptViewerHost()
{
    SessionHostStorageView *host = static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
    if (host->updateChain) host->updateChain->flags |= 2u;
    if (host->drawChain) host->drawChain->flags |= 2u;
    if (host->overlayChain) host->overlayChain->flags |= 2u;
    HostSuspendIds &ids = *reinterpret_cast<HostSuspendIds *>(host);
    if (!ids.initial)
        ids.initial = CreateSceneAnimationVmId(host->attachedFile, 0, 23, 0, 0).value;

    HostSuspendSettings &settings = *reinterpret_cast<HostSuspendSettings *>(&g_SessionSettings);
    if (!(host->primaryVms[0].flags.value & 1u))
    {
        for (unsigned int i = 0; i < 8; ++i)
            BindHostScript(host->attachedFile, &host->primaryVms[i], i + 13);
        for (unsigned int i = 0; i < 8; ++i)
            BindHostScript(host->attachedFile, &host->secondaryVms[i], i + 21);
        for (int i = 0; i < 2; ++i)
            BindHostScript(static_cast<AnimationDocumentView *>(g_AsciiScene->transitionFile), &host->pairedVms[i], i + 3);
        BindHostScript(host->attachedFile, &host->auxiliaryVms[0], 0x4f);
        BindHostScript(host->attachedFile, &host->auxiliaryVms[1], 0x50);
        BindHostScript(host->attachedFile, &host->auxiliaryVms[2], 0x50);
        BindHostScript(host->attachedFile, &host->auxiliaryVms[3], 0x50);
        NotifyAndRun(&host->auxiliaryVms[1], 7);
        NotifyAndRun(&host->auxiliaryVms[2], 8);
        NotifyAndRun(&host->auxiliaryVms[3], 9);
        int selected = host->unknown6788 + 1;
        NotifyAndRun(&host->auxiliaryVms[selected], static_cast<short>(settings.first + 10));
        if (++selected >= 4) selected = 1;
        NotifyAndRun(&host->auxiliaryVms[selected], static_cast<short>(settings.second + 10));
        if (++selected >= 4) selected = 1;
        NotifyAndRun(&host->auxiliaryVms[selected], static_cast<short>(settings.third + 10));
    }
    UpdateSessionHostLives(host, settings.lives, settings.lifeFragments);
    UpdateSessionHostBombs(host, settings.bombs, settings.bombFragments);
    HostSuspendRuntime &runtime = *reinterpret_cast<HostSuspendRuntime *>(&g_MainRuntime);
    if (runtime.mode != 8 && !(g_StageResourceFlags & 0x20))
        CreateSceneAnimationVmId(host->retainedFile, 1, 23, 0, 0);
    if (g_StageResourceFlags & 0x20)
    {
        SceneAnimationFileView *file = reinterpret_cast<SceneAnimationFileView *>(host->attachedFile);
        if (g_MainRuntime.flags & 0x8000)
        {
            EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
            ++g_MainRuntime.criticalDepth[9];
        }
        ++file->unknown130;
        SceneAnimationVmView *vm = AllocateSceneAnimationVm();
        CameraVector zero = {0.0f, 0.0f, 0.0f};
        vm->flags2 |= 1;
        vm->offset.x = zero.x;
        vm->offset.y = zero.y;
        vm->layer = 23;
        vm->offset.z = zero.z;
        file->BindScript(vm, 0x4d);
        PublishSceneVmPrimaryBack(vm);
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
            --g_MainRuntime.criticalDepth[9];
        }
    }
    BindHostScript(static_cast<AnimationDocumentView *>(g_AsciiScene->transitionFile), &host->finalVm, 0);
    if (g_StageVariant == 1 && !*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_SecondaryDialogueSession) + 0x74) && !settings.continued)
        CreateSceneAnimationVmId(host->attachedFile, 0x33, 23, 0, 0);
    if (runtime.displayDifficulty)
    {
        ids.first = CreateSceneAnimationVmId(host->attachedFile, settings.difficulty + 0x40, 23, 0, 0).value;
        SignalSecondaryAnimationEvent(AnimationVmId(ids.first), 3);
    }
    ids.second = CreateSceneAnimationVmId(host->attachedFile, settings.difficulty + 0x45, 23, 0, 0).value;
    SignalSecondaryAnimationEvent(AnimationVmId(ids.first), 3);
    host->cleanupState = 0;
}
