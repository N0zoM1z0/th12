#include "TitleOpeningPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "SceneAnimationFactory.hpp"
#include "MenuJoystick.hpp"
#include "SoundEffectEnqueue.hpp"

extern "C" int __stdcall TitleOpeningPageProbe(int operation, TitleSceneView *scene,
    RenderBatchView *renderer, unsigned int id, void *file, int script, int layer,
    const CameraVector *position, unsigned int flags, short event)
{
    switch (operation)
    {
    case 0: return UpdateTitleOpeningPage(scene);
    case 1: CreateTitleAnimationSlot(scene, script); break;
    case 2: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    case 3: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 4: SetConfigurationMenuState(reinterpret_cast<MenuJoystickView *>(scene), script); break;
    case 5: SetConfigurationMenuPage(reinterpret_cast<MenuJoystickView *>(scene), script); break;
    default: SignalSecondaryAnimationEvent(AnimationVmId(id), event); break;
    }
    return 0;
}
