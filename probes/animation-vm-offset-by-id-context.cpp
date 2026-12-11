#include "AnimationVmOffsetById.hpp"
#include "AnimationVmBindings.hpp"

// Preserve independent renderer inputs to the lookup, and the repeated
// ID-slot/position calls observed in the physical 0041FCC0 owner.
extern "C" AnimationVmView *__stdcall AnimationVmOffsetByIdProbe(int kind,
    RenderBatchView *renderer, const unsigned int *ids,
    const CameraVector *positions, int index)
{
    if (kind)
        return FindAnimationVmById(renderer, AnimationVmId(*ids));
    CopyAnimationVmOffsetFromId(ids, positions + index);
    CopyAnimationVmOffsetFromId(ids + 1, positions + index);
    return 0;
}
