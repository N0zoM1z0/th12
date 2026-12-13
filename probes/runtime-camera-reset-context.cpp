#include "RuntimeCameraReset.hpp"
#include "MainRuntime.hpp"

// Real typed storage for the global camera records in this selected graph.
MainRuntimeView g_MainRuntime;

extern "C" void __cdecl RuntimeCameraResetProbe()
{
    ResetRuntimeCameras();
}
