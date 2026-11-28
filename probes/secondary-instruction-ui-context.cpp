#include "SecondaryInstructionUi.hpp"
#include "SceneAnimationFactory.hpp"

// Independent actual inputs retain the complete UI services. This diagnostic
// address-anchor image is never executed as a game.
extern "C" void __stdcall SecondaryInstructionUiProbe(int operation, int value,
    const CameraVector *position, unsigned int value018, CameraVector **output,
    void *file, int layer, AnimationVmId *id)
{
    switch (operation)
    {
    case 0: PublishActorInstructionHostAnimation(); break;
    case 1: *output = CacheActorInstructionPosition(position); break;
    case 2: PublishActorInstructionPopup(value, position, value018); break;
    case 3: *id = CreateSceneAnimationVmId(file, value, layer, position, value018); break;
    }
}
