#pragma once
#include "SecondaryInstructionUi.hpp"

// Drawing reaches all thirteen physical slots; the publisher cycles only ten.
struct ActorPopupDrawingOwner
{
    unsigned char unknown000[0x10];
    AnimationDocumentView *file;
    int nextPopup;
    SceneAnimationVmView vm;
    ActorInstructionPopup popups[13];
};
typedef char ActorPopupDrawingLayout[(sizeof(ActorPopupDrawingOwner) == 0x80c &&
    offsetof(ActorPopupDrawingOwner, vm) == 0x18 &&
    offsetof(ActorPopupDrawingOwner, popups) == 0x4cc) ? 1 : -1];
int __stdcall DrawActorInstructionPopups(ActorPopupDrawingOwner *owner);
