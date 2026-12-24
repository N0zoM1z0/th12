#include "TitleOptionsPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "SecondaryDamageHelpers.hpp"

extern "C" int __stdcall TitleOptionsPageProbe(int operation, TitleSceneView *scene,
    void *file, int script, int layer, const CameraVector *position, unsigned int flags,
    unsigned int id, short event, int page)
{
    switch (operation)
    {
    // The dispatcher keeps the scene across the page call.
    case 0:
    {
        const int result = UpdateTitleState3(scene);
        SetConfigurationMenuPage(reinterpret_cast<MenuJoystickView *>(scene), result);
        return result;
    }
    case 1: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 2: SignalSecondaryAnimationEvent(AnimationVmId(id), event); break;
    case 3: SignalAndExecuteAnimationEvent(AnimationVmId(id), event); break;
    // Gameplay code tests the same timer helper with other periods.
    case 5: return reinterpret_cast<SecondaryDamageTimerView *>(id)->IsNewMultiple(page);
    default: SetConfigurationMenuPage(reinterpret_cast<MenuJoystickView *>(scene), page); break;
    }
    return 0;
}
