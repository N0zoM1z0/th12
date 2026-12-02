#include "ActorPopupInitialization.hpp"
#include "ActorPopupDrawingCallback.hpp"
#include "ActorPopupUpdate.hpp"
#include "AsciiSceneLifetime.hpp"
#include "ChainRegistration.hpp"
#include <new>

namespace
{
struct PopupChainFields
{
    unsigned char unknown000[8];
    ChainElement *update, *draw;
};
struct PopupChainElement : ChainElement
{
    PopupChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0; link.element = this; link.next = 0; link.previous = 0;
    }
};
inline ChainElement *MakePopupChain(ChainCallback callback, void *context)
{
    ChainElement *element = new PopupChainElement;
    element->SetCallback(callback);
    element->context = context;
    element->flags = (element->flags & ~2u) | 1u;
    return element;
}
}

int InitializeActorInstructionPopups(ActorPopupDrawingOwner *owner)
{
    owner->file = static_cast<AnimationDocumentView *>(g_AsciiScene->transitionFile);
    PopupChainFields &chains = *reinterpret_cast<PopupChainFields *>(owner);
    ChainElement *element = MakePopupChain(ActorPopupUpdateCallback, owner);
    AddToUpdateChain(element, 15);
    chains.update = element;
    element = MakePopupChain(ActorPopupDrawingCallback, owner);
    AddToDrawChain(element, 43);
    chains.draw = element;

    SceneAnimationVmView *vm = &owner->vm;
    AnimationDocumentView *file = owner->file;
    vm->Reset();
    vm->file = file;
    file->BindSprite(reinterpret_cast<AnimationVmView *>(vm), 196);
    return 0;
}
