#include "RuntimeDeviceState.hpp"

// Actual no-argument device-state owner; this anchor diagnostic is not run.
extern "C" void __stdcall RuntimeDeviceStateProbe()
{
    InitializeRuntimeDeviceState();
}
