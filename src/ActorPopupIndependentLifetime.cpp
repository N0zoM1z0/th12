#include "ActorPopupIndependentLifetime.hpp"
#include <new>

SessionVmOwner4524PrefixView *__stdcall ConstructActorPopupStorage(SessionVmOwner4524PrefixView *storage)
{
    return new(storage) SessionVmOwner4524PrefixView;
}

SessionVmOwner4524PrefixView *__stdcall DeleteActorPopupStorage(SessionVmOwner4524PrefixView *owner)
{
    owner->~SessionVmOwner4524PrefixView();
    ::operator delete(owner);
    return owner;
}
