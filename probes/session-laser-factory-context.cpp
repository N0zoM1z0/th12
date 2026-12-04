#include "SessionLaserFactory.hpp"

// Genuine new-expression/virtual initializer factory, address/ABI comparison
// only. Concrete data/vtable closure remains open; never execute this image.
extern "C" unsigned int __stdcall SessionLaserFactoryProbe(int family, const void *settings)
{
    return reinterpret_cast<const SessionLaserFactorySettingsView *>(settings)->CreateSessionLaser(family);
}
