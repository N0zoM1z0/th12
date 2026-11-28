#include "SecondaryRibbonEffect.hpp"
#include "SecondaryRibbonMath.hpp"
#include "StageTween.hpp"
#include "AngleMath.hpp"

typedef int (__fastcall *RibbonUpdate)(SceneAnimationVmView *);
extern "C" float __stdcall SecondaryRibbonUpdateProbe(int operation,
    SceneAnimationVmView *vm, SecondaryMotionView *motion, SecondaryMotionPair *pair,
    const SecondaryMotionPair *input, float angle, float radius, SecondaryRibbonPair *ribbon, RibbonUpdate *update)
{
    switch (operation)
    {
    case 0: return static_cast<float>(UpdateSecondaryRibbonEffect(vm));
    case 1: ComposeSecondaryMotion(motion); break;
    case 2: AdvanceSecondaryMotion(motion); break;
    case 3: RecomposeSecondaryMotion(motion); break;
    case 4: QuantizeSecondaryMotionPosition(motion); break;
    case 5: RotateSecondaryMotionPair(pair, input, angle); break;
    case 6: pair->SetPolar(angle, radius); break;
    case 7: ribbon->SetPolar(angle, radius); break;
    case 8: return SecondaryMotionAngleDifference(angle, radius);
    case 9: return SecondaryRibbonSegmentAngleDifference(angle, radius);
    case 10: return SecondaryRibbonReflectionAngleDifference(angle, radius);
    case 11: return NormalizeAngle(angle);
    case 12: *update = UpdateSecondaryRibbonEffect; return 0;
    }
    return motion->position.x;
}
