#include "ActorPopupInitialization.hpp"
#include "ChainRegistration.hpp"

// Real initialization plus independent registration/file/VM inputs retain the
// providers' native variable-priority and member-binding interfaces.
extern "C" int __stdcall ActorPopupInitializationProbe(ActorPopupDrawingOwner *owner,
    ChainElement *update, ChainElement *draw, int updatePriority, int drawPriority,
    AnimationDocumentView *file, AnimationVmView *vm, int sprite)
{
    int result = InitializeActorInstructionPopups(owner);
    result += AddToUpdateChain(update, updatePriority);
    result += AddToDrawChain(draw, drawPriority);
    return result + file->BindSprite(vm, sprite);
}
