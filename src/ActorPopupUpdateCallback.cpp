#include "ActorPopupUpdate.hpp"

int __fastcall ActorPopupUpdateCallback(void *context)
{
    return UpdateActorInstructionPopups(static_cast<ActorPopupDrawingOwner *>(context));
}
