#include "SessionHostUpdate.hpp"
#include "SceneAnimationVm.hpp"

extern "C" int __stdcall SessionHostUpdateProbe(SessionHostStorageView *host,
    SceneAnimationFileView *file, int script, const CameraVector *position,
    int layer, unsigned int flags)
{
    // Other owners call the shared factory with their own layers and positions.
    if (file)
        return file->CreateVmId(script, position, layer, flags).value;
    // Retain the callback through the real host registration, rather than
    // adding a direct call to the private worker.
    return InitializeSessionHost(host);
}
