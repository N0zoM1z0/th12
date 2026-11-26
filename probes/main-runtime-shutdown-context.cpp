#include "MainRuntimeShutdown.hpp"

// Borrowed dynamic receiver, not a reconstructed outer caller or runnable game.
extern "C" int __stdcall MainRuntimeShutdownProbe(InputDeviceOwnerView *owner)
{
    return ShutdownMainRuntime(owner);
}
