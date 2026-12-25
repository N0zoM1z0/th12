#include "SessionHostUpdate.hpp"
#include "SessionRetainedAnimationTick.hpp"
#include "AnimationVmEvents.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationVmBindings.hpp"
#include "SessionGrazeValue.hpp"
#include "SessionScore.hpp"

int __stdcall PlaySessionMusic(int track, int index);

// The registered host graph and the alternate tick caller, plus independent
// callers of the shared VM services so their arguments stay variable as in
// the full program. This non-runnable graph exists only for comparison.
extern "C" int __stdcall RetainedExecutionProbe(int operation, SessionHostStorageView *host,
    SessionRetainedAnimationStorageView *child, void *file, int script, int layer,
    const CameraVector *position, unsigned int flags, unsigned int id,
    RenderBatchView *renderer)
{
    switch (operation)
    {
    case 0: return TickStandaloneRetainedAnimation(child);
    case 1: return InitializeSessionHost(host);
    case 2: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    // The formatters also serve the ending, hint, music-room and HUD callers.
    case 3: static_cast<SceneAnimationVmView *>(file)->FormatPositionedText(0, 0xffffff,
        0, 0, 0, " "); break;
    case 6: static_cast<SceneAnimationVmView *>(file)->FormatRightAlignedText(flags, 0,
        layer, id, "%d", script); break;
    case 7: static_cast<SceneAnimationVmView *>(file)->FormatCenteredText(flags, 0,
        layer, id, "%d", script); break;
    // Other owners pass their own settings blocks to the score providers.
    case 8: return GetRoundedSessionGrazeValue(
        reinterpret_cast<const SecondaryGrazeSettingsView *>(host));
    case 9: reinterpret_cast<SessionScoreView *>(host)->AddRawScore(script); break;
    // The title and ending callers request the other music track.
    case 10: return PlaySessionMusic(script, layer);
    case 4: SignalSecondaryAnimationEvent(AnimationVmId(id), static_cast<short>(script)); break;
    case 5: SignalAndExecuteAnimationEvent(AnimationVmId(id), static_cast<short>(script)); break;
    default: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    }
    return 0;
}
