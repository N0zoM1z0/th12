#include "SessionLowerCleanup.hpp"

// Global releases called in sequence by the session teardown at 0040EE80.
// The same delete-through-singleton shape is exact for the actor files (004098E0).
void __cdecl ReleaseSessionOwner43c4()
{
    SessionVmOwner43c4View *self = static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4);
    if (self) delete self;
}

void __cdecl ReleaseSessionOwner4524()
{
    SessionVmOwner4524PrefixView *self = static_cast<SessionVmOwner4524PrefixView *>(g_SessionOwner4524);
    if (self) delete self;
}
