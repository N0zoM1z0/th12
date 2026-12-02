#include "ActorPopupCreation.hpp"
#include "ActorPopupInitialization.hpp"
#include "SessionLowerCleanup.hpp"
#include <new>

ActorPopupDrawingOwner *CreateActorInstructionPopups()
{
    SessionVmOwner4524PrefixView *owner = new SessionVmOwner4524PrefixView;
    if (InitializeActorInstructionPopups(reinterpret_cast<ActorPopupDrawingOwner *>(owner)))
    {
        delete owner;
        return 0;
    }
    return reinterpret_cast<ActorPopupDrawingOwner *>(owner);
}
