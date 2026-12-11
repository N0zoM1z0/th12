#include "RuntimeSceneStartup.hpp"
extern "C" int __stdcall RuntimeSceneResourcesProbe(int operation, MainRuntimeView *runtime)
{
    if (operation == 0) return InitializeRuntimeSceneResources(runtime);
    InitializeRuntimeCameras(runtime);
    return 0;
}
