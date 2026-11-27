#include "RuntimeSurfaceCapture.hpp"

// Dynamic actual receiver; no borrowed binding/interpreter implementation.
// The address-anchor diagnostic is never executed.
extern "C" void __stdcall RuntimeSurfaceCaptureProbe(RuntimeSurfaceCaptureView *runtime)
{
    CaptureRuntimeSurfaces(runtime);
}
