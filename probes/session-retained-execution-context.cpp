#include "SessionHostUpdate.hpp"
#include "SessionRetainedAnimationTick.hpp"
#include "AnimationVmEvents.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationVmBindings.hpp"

// The registered host graph and the alternate tick caller, plus independent
// callers of the shared VM services so their arguments stay variable as in
// the full program. This non-runnable graph exists only for comparison.
extern "C" int __stdcall RetainedExecutionProbe(int operation, SessionHostStorageView *host,
    SessionRetainedAnimationStorageView *child, void *file, int script, int layer,
    const CameraVector *position, unsigned int flags, unsigned int id,
    RenderBatchView *renderer)
{
    switch (operation)
    {
    case 0: return TickStandaloneRetainedAnimation(child);
    case 1: return InitializeSessionHost(host);
    case 2: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 4: SignalSecondaryAnimationEvent(AnimationVmId(id), static_cast<short>(script)); break;
    case 5: SignalAndExecuteAnimationEvent(AnimationVmId(id), static_cast<short>(script)); break;
    default: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    }
    return 0;
}
