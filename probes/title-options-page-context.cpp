#include "TitleOptionsPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"

extern "C" int __stdcall TitleOptionsPageProbe(int operation, TitleSceneView *scene,
    void *file, int script, int layer, const CameraVector *position, unsigned int flags,
    unsigned int id, short event, int page)
{
    switch (operation)
    {
    case 0: return UpdateTitleState3(scene);
    case 1: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 2: SignalSecondaryAnimationEvent(AnimationVmId(id), event); break;
    case 3: SignalAndExecuteAnimationEvent(AnimationVmId(id), event); break;
    default: SetConfigurationMenuPage(reinterpret_cast<MenuJoystickView *>(scene), page); break;
    }
    return 0;
}
