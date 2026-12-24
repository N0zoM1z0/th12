#include "TitleOpeningPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
struct OpeningPageFields
{
    unsigned char unknown000[0x18];
    void *verticalFile;
    unsigned char unknown01c[0x720 - 0x1c];
    unsigned int verticalVmId;
};
typedef char OpeningPageLayout[(offsetof(OpeningPageFields, verticalFile) == 0x18 &&
    offsetof(OpeningPageFields, verticalVmId) == 0x720) ? 1 : -1];

__forceinline unsigned int &Slot(TitleSceneView *scene, int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}
}

int __stdcall UpdateTitleOpeningPage(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    OpeningPageFields *fields = reinterpret_cast<OpeningPageFields *>(scene);
    switch (menu->state)
    {
    case 0:
        if (!FindAnimationVmById(g_RenderBatch, AnimationVmId(Slot(scene, 99))))
        {
            CreateTitleAnimationSlot(scene, 99);
            CreateTitleAnimationSlot(scene, 106);
            fields->verticalVmId = static_cast<SceneAnimationFileView *>(fields->verticalFile)->CreateVmId(0, 0, 23, 0).value;
        }
        SetConfigurationMenuState(menu, 1);
        {
            int count = scene->selection.position.count;
            scene->selection.position.current = count && count < 1 ? count - 1 : 0;
        }
        // The opening delay also runs on the setup frame.
    case 1:
        if (scene->time.current > 10)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        if (g_InputState.pressed & 0x80103)
        {
            SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, 106)), 6);
            SetConfigurationMenuState(menu, 4);
            QueueMenuSound(0, 14);
            SignalSecondaryAnimationEvent(AnimationVmId(fields->verticalVmId), 1);
        }
        break;
    case 3:
        break;
    case 4:
        if (scene->time.current >= 30)
            SetConfigurationMenuPage(menu, 1);
        break;
    }
    return 1;
}
