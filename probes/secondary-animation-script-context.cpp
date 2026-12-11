#include "SecondaryActorServices.hpp"
#include "SceneAnimationVm.hpp"

// Independent lookup and file inputs retain the actual helper interfaces.
extern "C" int __stdcall SecondaryAnimationScriptProbe(int operation,
    const unsigned int *id, int script, RenderBatchView *renderer,
    SceneAnimationFileView *file, SceneAnimationVmView *vm)
{
    switch (operation)
    {
    case 0: RebindSecondaryAnimation(id, script); break;
    case 1: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(*id)));
    default: file->RebindScript(vm, script); break;
    }
    return 0;
}
