#include "RuntimeSurfaces.hpp"

extern "C" void __stdcall RuntimeSurfacesProbe()
{
    ReleaseRuntimeSurfaces();
    ReleaseRuntimeSurfaces();
}
