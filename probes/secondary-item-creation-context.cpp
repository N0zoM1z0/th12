#include "SceneAnimationVm.hpp"

extern "C" int __stdcall SecondaryItemUpdateProbe(void *pool);

// Keep the registered item callback and the general factory inputs live.
// The effect-only calls must not specialize the whole file creator to script 211.
extern "C" unsigned int __stdcall ItemFileCreationProbe(void *pool,
    SceneAnimationFileView *file, int script, const CameraVector *position,
    int layer, unsigned int flags)
{
    if (pool) return SecondaryItemUpdateProbe(pool);
    return file->CreateVmId(script, position, layer, flags).value;
}
