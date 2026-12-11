#include "HintDisplay.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "AnimationVmTweenSetup.hpp"

// Independent genuine list/VM/animation inputs retain the actual providers.
extern "C" int __stdcall HintDisplayProbe(int operation, HintDisplayOwnerView *owner,
    HintListLink *first, SceneAnimationVmView *vm, SceneAnimationFileView *file,
    RenderBatchView *renderer, unsigned int id, int script, const AnimationFloatPair *initial,
    const AnimationFloatPair *target, int duration, unsigned char mode)
{
    if (operation == 0) return PublishReadyHints(first, owner);
    if (operation == 1) return HintDisplayUpdateCallback(owner);
    if (operation == 5) return reinterpret_cast<int>(&HintDisplayUpdateCallback);
    if (operation == 2) return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    if (operation == 3) { file->BindScript(vm, script); return 0; }
    ConfigureAnimationScaleTween(reinterpret_cast<AnimationVmTweenSetupView *>(vm), duration, mode, initial, target);
    return 0;
}
