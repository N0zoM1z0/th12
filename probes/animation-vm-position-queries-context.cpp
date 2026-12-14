#include "AnimationVmPositionQueries.hpp"
#include "AnimationVmRelatedScript.hpp"
#include "SceneAnimationVm.hpp"

extern "C" SceneAnimationVmView *__stdcall AnimationVmPositionQueriesProbe(int operation,
    RenderBatchView *renderer, unsigned int *id, const CameraVector *position,
    SceneAnimationVmView *vm, int script)
{
    switch (operation)
    {
    case 0: CopyAnimationVmOffsetFromIdB(id, position); break;
    case 1: PositionSecondaryAnimationVmB(reinterpret_cast<AnimationVmView *>(vm), position); break;
    case 2: return FindRelatedAnimationVmFromId(id, script);
    case 3: return FindRelatedAnimationVmByScript(vm, script);
    default: return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(renderer, AnimationVmId(*id)));
    }
    return vm;
}
