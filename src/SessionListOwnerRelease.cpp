#include "SessionListOwnerRelease.hpp"
#include <new>

SessionListOwner44f4PrefixView *__stdcall DestroyAndFreeSessionListOwner(
    SessionListOwner44f4PrefixView *owner)
{
    DestroySessionOwner44f4(owner);
    operator delete(owner);
    return owner;
}
