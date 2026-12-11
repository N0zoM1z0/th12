#include "TitleDifficultyPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "AnimationVmFlagBit.hpp"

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
    default: SetSecondaryAnimationFlagBit1(idCell); break;
    }
    return 0;
}
