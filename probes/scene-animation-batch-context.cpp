#include "SceneAnimationBatch.hpp"
#include "RuntimeSurfaceCapture.hpp"

extern "C" void __stdcall SceneAnimationBatchProbe(SceneAnimationVmView *first,
    unsigned int count, short event, int script, SceneAnimationFileView *file,
    int operation)
{
    if (operation == 0) NotifySceneAnimationBatch(first, count, event);
    else if (operation == 1) ExecuteSceneAnimationBatch(first, count);
    else if (operation == 2) BindSceneAnimationBatch(first, script, file, count);
    else CaptureRuntimeSurfaces(reinterpret_cast<RuntimeSurfaceCaptureView *>(first));
}
