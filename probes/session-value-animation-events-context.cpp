#include "SessionValueAnimationEvents.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"

// Independent genuine factory and lookup inputs preserve their interfaces.
extern "C" unsigned int __stdcall SessionValueAnimationEventsProbe(int operation,
    SessionHostStorageView *self, int selected, void *file, int script, int layer,
    const CameraVector *position, unsigned int flags, RenderBatchView *renderer, unsigned int id)
{
    if (operation == 0) RefreshSessionValueAnimationEvents(self, selected);
    else if (operation == 1) return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    else return reinterpret_cast<unsigned int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    return 0;
}
