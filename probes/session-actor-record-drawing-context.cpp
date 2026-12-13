#include "SessionActorRecordDrawing.hpp"
#include "StageSceneDrawing.hpp"

// Preserve the installed callback's ordinary function-pointer contract,
// the independent six-layer owner, and the genuine renderer entry.
extern "C" int __stdcall SessionActorRecordDrawingProbe(SessionActorFilesStorageView *owner,
    ChainElement *element, RenderBatchView *renderer, SceneAnimationVmView *vm, int operation)
{
    if (operation == 0) return DrawSessionActorRecordPool(owner);
    if (operation == 1)
    {
        element->SetCallback(SessionActorFilesDrawCallback);
        element->context = owner;
        return 0;
    }
    if (operation == 2) return DrawSceneAnimationVm(renderer, vm);
    return DrawSessionActorRecordLayer(operation, owner);
}
