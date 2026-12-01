#include "ActorPopupDrawing.hpp"

int __fastcall ActorPopupDrawingCallback(void *context)
{
    return DrawActorInstructionPopups(static_cast<ActorPopupDrawingOwner *>(context));
}
