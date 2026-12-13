#include "RuntimeLaunchContext.hpp"

extern "C" int __cdecl RuntimeLaunchContextProbe()
{
    return InspectRuntimeLaunchContext();
}
