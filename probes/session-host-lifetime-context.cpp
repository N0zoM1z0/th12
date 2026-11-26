#include "SessionHostLifetime.hpp"
#include <new>

// Independent genuine lifetime inputs; this anchor image is never executed.
extern "C" unsigned int __stdcall SessionHostLifetimeProbe(int operation, SessionHostStorageView *self)
{
    if (operation==0) return reinterpret_cast<unsigned int>(CreateSessionHost());
    if (operation==1) return reinterpret_cast<unsigned int>(new (self) SessionHostStorageView);
    if (operation==2) return InitializeSessionHost(self);
    if (operation==4) self->~SessionHostStorageView();
    else ReleaseSessionHost();
    return 0;
}
