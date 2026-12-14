#include "ActorPopupIndependentLifetime.hpp"

extern "C" SessionVmOwner4524PrefixView *__stdcall ActorPopupIndependentLifetimeProbe(
    SessionVmOwner4524PrefixView *owner, int operation)
{
    if (operation)
        return DeleteActorPopupStorage(owner);
    return ConstructActorPopupStorage(owner);
}
