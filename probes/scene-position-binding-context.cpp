#include "RuntimeSurfaceCapture.hpp"
#include "SceneAnimationVm.hpp"

// Use the general factory caller for the private position binder. The actual
// normal-COFF surface capture keeps the ordinary binder's stack inputs separate.
// This diagnostic address-anchor image is not an executable game fixture.
extern "C" unsigned int __stdcall ScenePositionBindingProbe(
    RuntimeSurfaceCaptureView *runtime, SceneAnimationFileView *file, int script,
    int layer, const CameraVector *position, unsigned int flags)
{
    if (runtime) CaptureRuntimeSurfaces(runtime);
    return file->CreateVmId(script, position, layer, flags).value;
}
