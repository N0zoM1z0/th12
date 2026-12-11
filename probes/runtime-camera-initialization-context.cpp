#include "RuntimeSceneStartup.hpp"
extern "C" void __stdcall RuntimeCameraInitializationProbe(MainRuntimeView *runtime)
{
    InitializeRuntimeCameras(runtime);
}
