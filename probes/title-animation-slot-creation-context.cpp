#include "TitleAnimationSlotCreation.hpp"
#include "SceneAnimationFactory.hpp"

// The title-menu entry derives the script from the slot. The independent
// creation call retains the factory's genuine variable inputs.
extern "C" unsigned int __stdcall TitleAnimationSlotCreationProbe(int kind,
    TitleSceneView *scene, int slot, void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    if (kind)
        return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    CreateTitleAnimationSlot(scene, slot);
    return 0;
}
