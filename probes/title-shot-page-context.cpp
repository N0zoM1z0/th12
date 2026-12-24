#include "TitleShotPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "AnimationVmFlagBit.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionMusicFade.hpp"
#include "AnimationVmEvents.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionStart.hpp"
#include "SessionHostState.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RenderBatch.hpp"

extern int g_SecondaryActorDifficulty;

extern "C" int __stdcall TitleShotPageProbe(int operation, TitleSceneView *scene,
    RenderBatchView *renderer, unsigned int *id, int script, void *file, int layer,
    const CameraVector *position, unsigned int flags)
{
    switch (operation)
    {
    case 0: return UpdateTitleState7(scene);
    case 1: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(*id)));
    case 2: return FindSecondaryAnimationByScript(id, script).value;
    case 3: ClearSecondaryAnimationFlagBit1(id); return 0;
    // Other pages pass other events to the same event service.
    case 4: SignalAndExecuteAnimationEvent(AnimationVmId(*id), static_cast<short>(script)); return 0;
    // The full program takes these globals' addresses, so stores through
    // arbitrary pointers may alias them.
    case 5: return reinterpret_cast<int>(&g_InputState);
    case 6: return reinterpret_cast<int>(&g_SecondaryActorDifficulty);
    case 7: return reinterpret_cast<int>(&g_ReplayRecordingWorkspace);
    case 8: return reinterpret_cast<int>(&g_RenderBatch);
    case 9: return reinterpret_cast<int>(&g_SessionHostPrimarySelection);
    case 10: return reinterpret_cast<int>(&UpdateTitleState7);
    // Other scenes create their own transitions and fades.
    case 11: return reinterpret_cast<int>(CreateStageTransition(script, layer, flags,
        *id, operation, script));
    case 12: ShowSessionTransitionOverlay(static_cast<float>(script),
        static_cast<float>(layer)); return 0;
    case 13: return QueueSessionMusicFade(static_cast<float>(script));
    default: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    }
}
