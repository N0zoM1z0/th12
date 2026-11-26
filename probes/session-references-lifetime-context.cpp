#include "SessionReferencesLifetime.hpp"

// Borrowed prefix and real global release; no constructor is invented here.
extern "C" void __stdcall SessionReferencesLifetimeProbe(int operation,
    SessionReferencesLifetimePrefixView *self)
{
    if (operation) self->~SessionReferencesLifetimePrefixView();
    else ReleaseSessionReferences();
}
