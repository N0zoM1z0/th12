#include "RuntimeSceneStartup.hpp"
#include "SceneAnimationVm.hpp"
#include <new>
extern "C" int __stdcall RuntimeSceneResourcesProbe(int operation, MainRuntimeView *runtime)
{
    if (operation == 0) return InitializeRuntimeSceneResources(runtime);
    if (operation == 2) return reinterpret_cast<int>(new (runtime) SceneAnimationVmView);
    InitializeRuntimeCameras(runtime);
    return 0;
}
