#include "SessionThreeChainOwnerRelease.hpp"

extern "C" SessionThreeChainOwner4534PrefixView *__stdcall SessionThreeChainOwnerReleaseProbe(
    SessionThreeChainOwner4534PrefixView *owner, int releaseStorage)
{
    if (releaseStorage) return DestroyAndFreeSessionThreeChainOwner(owner);
    DestroySessionOwner4534(owner);
    return owner;
}
