#include "SessionRetainedPoolLifetime.hpp"

// Drive the registered callback with a live pool. This link graph is not runnable.
extern "C" int __stdcall SecondaryItemUpdateProbe(void *pool)
{
    return SessionRetainedPoolUpdateCallback(pool);
}
