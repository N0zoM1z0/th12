#include "SecondaryMasterScheduling.hpp"

// Dynamic real input retains the complete scheduler and its timer callee.
// The address-anchor diagnostic image is never executed.
extern "C" int __stdcall SecondaryMasterUpdateProbe(SecondaryMasterView *master)
{
    return UpdateSecondaryMasterActors(master);
}
