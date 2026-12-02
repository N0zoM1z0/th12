#include "ActorPopupDrawing.hpp"
#include "ActorPopupDrawingCallback.hpp"

int __fastcall ActorPopupDrawingCallback(void *context)
{
    return DrawActorInstructionPopups(static_cast<ActorPopupDrawingOwner *>(context));
}
