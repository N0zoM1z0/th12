#include "SessionReplayOwnerLifetime.hpp"
#include <new>

// Independent dynamic lifetime inputs; this anchor image is never executed.
extern "C" unsigned int __stdcall SessionReplayOwnerProbe(int operation,
    SessionReplayOwnerView *self)
{
    if (operation==0) return reinterpret_cast<unsigned int>(CreateSessionReplayOwner());
    if (operation==1) return reinterpret_cast<unsigned int>(new (self) SessionReplayOwnerView);
    if (operation==2) return InitializeSessionReplayOwner(self);
    DestroySessionOwner4510(self);
    return 0;
}
