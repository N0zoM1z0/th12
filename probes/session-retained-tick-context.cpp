#include "SessionHostUpdate.hpp"
#include "SessionRetainedAnimationTick.hpp"

// Keep both the registered host graph and the observed alternate caller.
// The two real code paths combine only in this non-runnable comparison graph.
extern "C" int __stdcall RetainedInterpreterProbe(SessionHostStorageView *host,
    SessionRetainedAnimationStorageView *child, int standalone)
{
    if (standalone) return TickStandaloneRetainedAnimation(child);
    return InitializeSessionHost(host);
}
