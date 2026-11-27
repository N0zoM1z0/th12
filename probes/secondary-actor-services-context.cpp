#include "SecondaryActorServices.hpp"

// Independent real inputs; the lower rebind owner is reached by its actual
// ID-lookup wrapper. This address-anchor diagnostic image is never executed.
extern "C" int __stdcall SecondaryActorServicesProbe(int operation,
    const unsigned int *id, const CameraVector *position, int script, RenderBatchView *renderer)
{
    switch (operation)
    {
    case 0: return SecondaryActorDistortionStatus();
    case 1: PositionSecondaryAnimationById(id, position); break;
    case 2: RebindSecondaryAnimation(id, script); break;
    case 3: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(*id)));
    }
    return 0;
}
