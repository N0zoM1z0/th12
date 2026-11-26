#include "SessionRetainedPoolLifetime.hpp"
#include <new>

// Genuine dynamic lifetime inputs; this address-anchor image is never run.
extern "C" unsigned int __stdcall SessionRetainedPoolProbe(int operation,SessionRetainedPoolStorageView *self)
{
    if (operation==0) return reinterpret_cast<unsigned int>(CreateSessionRetainedPool());
    if (operation==1) return reinterpret_cast<unsigned int>(new(self) SessionRetainedPoolStorageView);
    if (operation==2) return InitializeSessionRetainedPool(self);
    if (operation==3) { self->~SessionRetainedPoolStorageView(); return 0; }
    ReleaseSessionRetainedPool();
    return 0;
}
