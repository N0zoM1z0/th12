#include "SecondaryMasterLifecycle.hpp"

extern "C" void __stdcall SecondaryMasterPrecleanupProbe(SecondaryMasterView *master)
{
    PrepareSecondaryMasterDestruction(master);
}
