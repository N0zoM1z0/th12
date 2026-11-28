#include "SessionRetainedAnimationConstruction.hpp"
#include "SceneAnimationFactory.hpp"
#include <new>

// Independent actual entry/index inputs and the general factory contract.
// This diagnostic address-anchor image is never executed as a game.
extern "C" void __stdcall SessionRetainedAnimationConstructionProbe(int operation,
    SessionRetainedAnimationStorageView *storage, const unsigned char *entry,
    int index, void *file, int script, int layer, const CameraVector *position,
    unsigned int flags, AnimationVmId *id)
{
    switch (operation)
    {
    case 0: new (storage) SessionRetainedAnimationStorageView(entry); break;
    case 1: SelectSessionRetainedAnimation(index); break;
    case 2: *id = CreateSceneAnimationVmId(file, script, layer, position, flags); break;
    }
}
