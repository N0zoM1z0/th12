#include "TitleCharacterPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationVmScriptLookup.hpp"
#include "AnimationVmFlagBit.hpp"
#include "SceneAnimationFactory.hpp"

extern "C" int __stdcall TitleCharacterPageProbe(int operation, TitleSceneView *scene,
    RenderBatchView *renderer, unsigned int *id, int script, void *file, int layer,
    const CameraVector *position, unsigned int flags)
{
    switch (operation)
    {
    case 0: return UpdateTitleState6(scene);
    case 1: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(*id)));
    case 2: return FindSecondaryAnimationByScript(id, script).value;
    case 3: ClearSecondaryAnimationFlagBit1(id); return 0;
    default: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    }
}
