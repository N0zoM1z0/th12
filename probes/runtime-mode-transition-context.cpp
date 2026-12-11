#include "RuntimeModeTransition.hpp"
#include "RuntimeCritical.hpp"
#include "RuntimeSessionLifetime.hpp"
extern "C" int __stdcall RuntimeModeTransitionProbe(int operation, MainRuntimeView *runtime, int index)
{
    if (operation == 0) return AdvanceRuntimeMode(runtime);
    if (operation == 1) return reinterpret_cast<int>(CreateSecondarySession(index));
    LeaveRuntimeCriticalSection(runtime,index);
    return 0;
}
