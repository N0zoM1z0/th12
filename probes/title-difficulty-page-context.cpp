#include "TitleDifficultyPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "AnimationVmFlagBit.hpp"
#include "AnimationVmEvents.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionStart.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RenderBatch.hpp"

extern int g_SecondaryActorDifficulty, g_TitleMainDifficulty;

extern "C" int __stdcall TitleDifficultyPageProbe(int operation, TitleSceneView *scene,
    int slot, RenderBatchView *renderer, unsigned int id, void *file, int script,
    int layer, const CameraVector *position, unsigned int flags, const unsigned int *idCell)
{
    switch (operation)
    {
    case 0: return UpdateTitleState5(scene);
    case 1: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 2: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 3: RetireTitleAnimationSlot(scene, slot); break;
    case 4: ClearSecondaryAnimationFlagBit1(idCell); break;
    // Other pages pass other events to the same event service.
    case 5: SignalAndExecuteAnimationEvent(AnimationVmId(id), static_cast<short>(script)); return 0;
    // The full program takes these globals' addresses, so stores through
    // arbitrary pointers may alias them.
    case 6: return reinterpret_cast<int>(&g_InputState);
    case 7: return reinterpret_cast<int>(&g_SecondaryActorDifficulty);
    case 8: return reinterpret_cast<int>(&g_TitleMainDifficulty);
    case 9: return reinterpret_cast<int>(&g_ReplayRecordingWorkspace);
    case 10: return reinterpret_cast<int>(&g_RenderBatch);
    default: SetSecondaryAnimationFlagBit1(idCell); break;
    }
    return 0;
}
