#include "SecondaryScriptCore.hpp"

// Independent input, preserving the native release-then-reset call sequence.
// This address-anchor diagnostic image is never executed.
extern "C" void __stdcall SecondaryThreadLifetimeProbe(SecondaryManager *self)
{
    ReleaseSecondaryAuxiliaryThreads(self);
    ResetSecondaryMainThread(self);
}
