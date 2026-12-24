#include "TitleStageSelection.hpp"
#include "TitleSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "MenuKeyboardSnapshot.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneTransitionCreation.hpp"

extern "C" int __stdcall TitleStageSelectionProbe(int operation, TitleSceneView *scene,
    int slot, unsigned char *keys, void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    switch (operation)
    {
    case 0: return UpdateTitleState8(scene);
    case 1: return ReadMenuKeyboardSnapshot(keys);
    case 2: RetireTitleAnimationSlot(scene, slot); return 0;
    // Other scenes create their own transitions.
    case 3: return reinterpret_cast<int>(CreateStageTransition(script, layer, flags,
        slot, operation, script));
    default: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    }
}
