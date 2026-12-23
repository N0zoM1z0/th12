#include "SessionHostUpdate.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationVmBindings.hpp"

extern "C" int __stdcall SessionHostUpdateProbe(SessionHostStorageView *host,
    SceneAnimationFileView *file, int script, const CameraVector *position,
    int layer, unsigned int flags)
{
    // Other owners call the shared factory with their own layers and positions.
    if (file)
        return file->CreateVmId(script, position, layer, flags).value;
    // The lookup also serves callers with their own renderer, so LTCG cannot
    // specialize it to g_RenderBatch.
    if (flags)
        return FindAnimationVmById(reinterpret_cast<RenderBatchView *>(host),
            AnimationVmId(static_cast<unsigned int>(script))) != 0;
    // Retain the callback through the real host registration, rather than
    // adding a direct call to the private worker.
    return InitializeSessionHost(host);
}
