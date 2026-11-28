#include "SecondaryMasterCleanup.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"
#include "StageTween.hpp"

// Independent actual lower inputs retain factory and timer contracts.
// This diagnostic address-anchor image is never executed.
extern "C" int __stdcall SecondaryScriptCleanupProbe(int kind, int scriptBase,
    SceneAnimationFileView *file, const CameraVector *position, int script,
    int layer, StageTimerView *timer)
{
    if (kind == 1) return CreateSceneAnimationVmId(file, script, layer, position, 1).value;
    if (kind == 2) return AdvanceStageTimer(timer);
    return RequestSecondaryActorsByScriptCleanup(scriptBase);
}
