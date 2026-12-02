#include "ActorPopupCreation.hpp"
#include "ActorPopupInitialization.hpp"
#include "SessionLowerCleanup.hpp"
#include <new>
#include <string.h>

namespace
{
struct PopupStateFields { unsigned int flags; };

// Real member construction precedes the enclosing owner's native clear. The
// existing lifetime prefix owns the VM destructor and removes both chains.
struct ActorPopupStorage : SessionVmOwner4524PrefixView
{
    ActorInstructionPopup popups[13];
    ActorPopupStorage()
    {
        memset(this, 0, sizeof(*this));
        reinterpret_cast<PopupStateFields *>(this)->flags |= 2u;
        g_SessionOwner4524 = this;
    }
};
typedef char PopupStorageLayout[(sizeof(ActorPopupStorage) == 0x80c &&
    offsetof(ActorPopupStorage, vm) == 0x18 &&
    offsetof(ActorPopupStorage, popups) == 0x4cc) ? 1 : -1];
}

ActorPopupDrawingOwner *CreateActorInstructionPopups()
{
    ActorPopupStorage *owner = new ActorPopupStorage;
    if (InitializeActorInstructionPopups(reinterpret_cast<ActorPopupDrawingOwner *>(owner)))
    {
        delete owner;
        return 0;
    }
    return reinterpret_cast<ActorPopupDrawingOwner *>(owner);
}
