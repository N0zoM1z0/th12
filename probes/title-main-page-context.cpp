#include "TitleMainPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "TitleAnimationSlotEvents.hpp"
#include "AnimationVmRelatedScript.hpp"
#include "StageTween.hpp"
#include "SceneAnimationFactory.hpp"

extern "C" int __stdcall TitleMainPageProbe(int operation, TitleSceneView *scene,
    int slot, int script, short event, RenderBatchView *renderer,
    SceneAnimationVmView *root, unsigned int id, void *file, int layer,
    const CameraVector *position, unsigned int flags)
{
    switch (operation)
    {
    case 0: return UpdateTitleState1(scene);
    case 1: CreateTitleAnimationSlot(scene, slot); break;
    case 2: SignalTitleRootRelatedAnimation(scene, script); break;
    case 3: SignalAndExecuteTitleSlotRelatedAnimation(scene, slot, script, event); break;
    case 4: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 5: return reinterpret_cast<int>(FindRelatedAnimationVmByScript(root, script));
    case 6: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 7: SetStageTimer(&scene->time, slot); break;
    case 8: SignalSecondaryAnimationEvent(AnimationVmId(id), event); break;
    case 9: SignalAndExecuteAnimationEvent(AnimationVmId(id), event); break;
    default: SetConfigurationMenuState(reinterpret_cast<MenuJoystickView *>(scene), slot); break;
    }
    return 0;
}
