#include "SecondaryItemDrawing.hpp"
#include "StageSceneDrawing.hpp"

// The pool callback uses the real pool. Independent renderer and VM inputs
// retain the actual DrawSceneAnimationVm helper interface.
extern "C" int __stdcall SecondaryItemDrawingProbe(int operation, SecondaryItemPoolView *pool,
    RenderBatchView *renderer, SceneAnimationVmView *vm)
{
    if (operation) return DrawSceneAnimationVm(renderer, vm);
    return DrawSecondaryItemPool(pool);
}
