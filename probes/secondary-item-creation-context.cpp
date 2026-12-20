#include "SceneAnimationVm.hpp"
#include "RuntimeSurfaceCapture.hpp"

extern "C" int __stdcall SecondaryItemUpdateProbe(void *pool);

// Keep the registered item callback and the general factory inputs live.
// The effect-only calls must not specialize the whole file creator to script 211.
// The actual surface caller keeps the ordinary binder's file and stack inputs.
extern "C" unsigned int __stdcall ItemFileCreationProbe(void *pool,
    SceneAnimationFileView *file, int script, const CameraVector *position,
    int layer, unsigned int flags, RuntimeSurfaceCaptureView *runtime)
{
    if (pool) return SecondaryItemUpdateProbe(pool);
    if (runtime) CaptureRuntimeSurfaces(runtime);
    return file->CreateVmId(script, position, layer, flags).value;
}
