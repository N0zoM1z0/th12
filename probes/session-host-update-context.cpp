#include "SessionHostUpdate.hpp"

extern "C" int __stdcall SessionHostUpdateProbe(SessionHostStorageView *host)
{
    // Retain the callback through the real host registration, rather than
    // adding a direct call to the private worker.
    return InitializeSessionHost(host);
}
