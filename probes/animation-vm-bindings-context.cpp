#include "AnimationVmBindings.hpp"

// Independent actual inputs retain every complete owner and the real lookup.
// This address-anchor diagnostic image is never executed.
extern "C" int __stdcall AnimationVmBindingsProbe(int kind, RenderBatchView *renderer,
    unsigned int *id, AnimationVmView *vm, const CameraVector *position)
{
    switch (kind)
    {
    case 0: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(*id)));
    case 1: return reinterpret_cast<int>(ClearMissingAnimationId(id));
    case 2: return ValidateSecondaryAnimationId(id);
    case 3: ReleaseSecondaryAnimation(AnimationVmId(*id)); break;
    case 4: CopyAnimationVmOffsetA(AnimationVmId(*id), position); break;
    case 5: CopyAnimationVmOffsetB(AnimationVmId(*id), position); break;
    case 6: PositionSecondaryAnimation(AnimationVmId(*id), position); break;
    case 7: PositionSecondaryAnimationVm(vm, position); break;
    case 8: return reinterpret_cast<int>(GetAnimationVmOffset(renderer, AnimationVmId(*id)));
    }
    return 0;
}
