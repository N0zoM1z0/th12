#include "SecondaryRibbonEffect.hpp"
#include "AngleMath.hpp"
#include "StageTween.hpp"

typedef int (__fastcall *RibbonInitializer)(SceneAnimationVmView *, const SecondaryRibbonInput *);
extern "C" int __stdcall SecondaryRibbonEffectProbe(int operation,
    SceneAnimationVmView *vm, const SecondaryRibbonInput *input, RibbonInitializer *initialize,
    StageTimerView *time, int frame, float angle, SecondaryActorReferencesView *owner,
    float radius, float scalar, int damage)
{
    if (operation == 1) { *initialize = InitializeSecondaryRibbonEffect; return 0; }
    if (operation == 2) { SetStageTimer(time, frame); return 0; }
    if (operation == 3) return static_cast<int>(NormalizeAngle(angle));
    if (operation == 4) return reinterpret_cast<int>(CreateSecondaryCircularDamage(
        owner, &input->reference, radius, scalar, frame, damage));
    return InitializeSecondaryRibbonEffect(vm, input);
}
