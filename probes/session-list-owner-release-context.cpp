#include "SessionListOwnerRelease.hpp"

// Retain the independent destruction and deletion contracts, with a genuine
// dynamic owner rather than a fixed global instance.
extern "C" SessionListOwner44f4PrefixView *__stdcall SessionListOwnerReleaseProbe(
    SessionListOwner44f4PrefixView *owner, int releaseStorage)
{
    if (releaseStorage)
        return DestroyAndFreeSessionListOwner(owner);
    DestroySessionOwner44f4(owner);
    return owner;
}
