#include "SecondaryShotUpdate.hpp"
#include "SecondaryShotFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationGeometryMode.hpp"
#include "StageTween.hpp"

extern "C" int __stdcall SecondaryShotUpdateProbe(int operation,
    SecondaryActorReferencesView *owner, RenderBatchView *renderer, unsigned int id,
    SecondaryMotionView *motion, CameraVector *corners, StageTimerView *timer)
{
    switch (operation)
    {
    case 0: return UpdateSecondaryShots(owner);
    case 1: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 2: BuildAnimationQuadForMode(FindAnimationVmById(renderer, AnimationVmId(id)), corners); break;
    case 3: ComposeSecondaryMotion(motion); break;
    case 4: return AdvanceStageTimer(timer);
    default: ReleaseSecondaryAnimation(AnimationVmId(id)); break;
    }
    return 0;
}
