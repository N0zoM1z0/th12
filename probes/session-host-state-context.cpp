#include "SessionHostState.hpp"

// Dynamic direct/startup inputs reflect the two observed native caller paths.
// The diagnostic image is never executed.
extern "C" int __stdcall SessionHostStateProbe(int operation, SessionHostStorageView *self)
{
    if (operation) return LoadSessionHostState(self);
    return InitializeSessionHost(self);
}
