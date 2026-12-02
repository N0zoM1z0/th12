#include "ActorPopupCreation.hpp"
#include "ChainRegistration.hpp"
#include "StageSceneStorage.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <new>

extern "C" int __stdcall ActorPopupInitializationProbe(ActorPopupDrawingOwner *,
    ChainElement *, ChainElement *, int, int, AnimationDocumentView *, AnimationVmView *, int);
void __cdecl ReleaseSessionOwner4524();

extern "C" ActorPopupDrawingOwner *__stdcall ActorPopupCreationProbe(int operation,
    ActorPopupDrawingOwner *owner, ChainElement *update, ChainElement *draw,
    int updatePriority, int drawPriority, AnimationDocumentView *file,
    AnimationVmView *vm, int sprite, StageSceneStorageView *stage,
    SecondaryDialogueSessionView *session)
{
    if (operation == 0) return CreateActorInstructionPopups();
    if (operation == 1)
    {
        ReleaseSessionOwner4524();
        return 0;
    }
    if (operation == 2)
    {
        UnregisterChainElement(g_ChainManager, update);
        return owner;
    }
    if (operation == 3)
    {
        new (stage) StageSceneStorageView;
        return owner;
    }
    if (operation == 4)
    {
        DestroyRuntimeSession(session);
        return owner;
    }
    ActorPopupInitializationProbe(owner, update, draw, updatePriority, drawPriority,
        file, vm, sprite);
    return owner;
}
