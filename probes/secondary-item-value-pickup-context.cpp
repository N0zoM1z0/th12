#include "SecondaryItemValuePickup.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "SessionValueQueue.hpp"
#include "AnimationVmPositionTweenSetup.hpp"
#include "SecondaryInstructionUi.hpp"
#include "SessionValueAnimationEvents.hpp"

// Independent genuine arguments retain the providers used by the item owner.
extern "C" int __stdcall SecondaryItemValuePickupProbe(int operation, int selector,
    SecondaryItemView *item, SessionValueQueueView *queue, RenderBatchView *renderer,
    AnimationVmExecutionView *vm, void *file, const CameraVector *position, unsigned int flags)
{
    switch (operation)
    {
    case 0: return ApplySecondaryItemValuePickup(item, selector);
    case 1: return queue->Push(selector);
    case 2: return CreateSceneAnimationVmId(file, selector, selector, position, flags).value;
    case 3: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(flags)));
    case 4: ConfigureAnimationPositionTween(vm, selector, static_cast<unsigned char>(flags), position, &item->primaryVm.position); break;
    case 5: PublishActorInstructionPopup(selector, position, flags); break;
    case 6: RefreshSessionValueAnimationEvents(static_cast<SessionHostStorageView *>(file), selector); break;
    }
    return 0;
}
