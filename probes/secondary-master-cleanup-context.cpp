#include "SecondaryMasterCleanup.hpp"
#include "SceneAnimationFactory.hpp"

// Preserve the actual general factory contract alongside the cleanup caller.
// This address-anchor diagnostic is never run as a game.
extern "C" void __stdcall SecondaryMasterCleanupProbe(int operation, void *file,
    int script, int layer, const CameraVector *position, unsigned int flags,
    AnimationVmId *id)
{
    if (operation) *id = CreateSceneAnimationVmId(file, script, layer, position, flags);
    else RequestSecondaryMasterActorCleanup();
}
