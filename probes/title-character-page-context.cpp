#include "TitleCharacterPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "AnimationVmFlagBit.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "InputBackend.hpp"
#include "SessionHostState.hpp"
#include "RuntimeSessionStart.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RenderBatch.hpp"

extern "C" int __stdcall TitleCharacterPageProbe(int operation, TitleSceneView *scene,
    RenderBatchView *renderer, unsigned int *id, int script, void *file, int layer,
    const CameraVector *position, unsigned int flags)
{
    switch (operation)
    {
    case 0: return UpdateTitleState6(scene);
    case 1: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(*id)));
    case 2: return FindSecondaryAnimationByScript(id, script).value;
    case 3: ClearSecondaryAnimationFlagBit1(id); return 0;
    // The full program takes these globals' addresses, so stores through
    // arbitrary pointers may alias them.
    case 4: return reinterpret_cast<int>(&g_InputState);
    case 5: return reinterpret_cast<int>(&g_SessionHostPrimarySelection);
    case 6: return reinterpret_cast<int>(&g_SecondaryActorDifficulty);
    case 7: return reinterpret_cast<int>(&g_ReplayRecordingWorkspace);
    case 8: return reinterpret_cast<int>(&g_RenderBatch);
    // Other pages pass other events to the same event service.
    case 9: SignalAndExecuteAnimationEvent(AnimationVmId(*id), static_cast<short>(script)); return 0;
    default: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    }
}
