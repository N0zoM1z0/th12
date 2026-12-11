#include "SessionThreeChainOwnerRelease.hpp"
#include <new>

SessionThreeChainOwner4534PrefixView *__stdcall DestroyAndFreeSessionThreeChainOwner(
    SessionThreeChainOwner4534PrefixView *owner)
{
    DestroySessionOwner4534(owner);
    operator delete(owner);
    return owner;
}
