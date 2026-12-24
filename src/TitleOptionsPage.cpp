#include "TitleOptionsPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "SecondaryDamageHelpers.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"

namespace
{
struct TitleOptionsSettingsView
{
    unsigned char unknown000[0x1e8];
    signed char musicVolume, effectVolume, unknown1ea;
};
typedef char TitleOptionsSettingsLayout[(offsetof(TitleOptionsSettingsView, musicVolume) == 0x1e8 &&
    offsetof(TitleOptionsSettingsView, effectVolume) == 0x1e9) ? 1 : -1];

__forceinline unsigned int &OptionsId(TitleSceneView *scene)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[1];
}
// The animation services take the stored word by reference as an id.
__forceinline const AnimationVmId &VmId(const unsigned int &value)
{
    return reinterpret_cast<const AnimationVmId &>(value);
}
__forceinline int ClampRow(int value, int count)
{
    if (value >= count) return count - 1;
    const int nonnegativeMask = value < 0 ? 0 : -1;
    return value & nonnegativeMask;
}
__forceinline void SetRow(MenuSelectionView &selection, int value)
{
    const int count = selection.position.count;
    if (count) selection.position.current = ClampRow(value, count);
    else selection.position.current = value;
}
__forceinline bool MenuInputActive(unsigned int buttons)
{
    return (g_InputState.pressed & buttons) || (g_InputState.repeat & buttons);
}
// Up and down move the cursor; returns whether the row changed.
__forceinline bool NavigateList(MenuSelectionView &selection)
{
    selection.position.previous = selection.position.current;
    if (MenuInputActive(0x10))
        MoveMenuSelection(&selection, -1);
    if (MenuInputActive(0x20))
        MoveMenuSelection(&selection, 1);
    return selection.position.previous != selection.position.current;
}
__forceinline void RefreshSelection(TitleSceneView *scene, short baseEvent)
{
    SignalAndExecuteAnimationEvent(VmId(OptionsId(scene)), 3);
    SignalSecondaryAnimationEvent(VmId(OptionsId(scene)),
        static_cast<short>(scene->selection.position.current + baseEvent));
    HighlightTitleOptions(scene);
}
}

int __stdcall UpdateTitleState3(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    TitleOptionsSettingsView &settings =
        *reinterpret_cast<TitleOptionsSettingsView *>(&g_MainRuntime);
    switch (menu->state)
    {
    case 0:
        scene->selection.position.count = 5;
        SetRow(scene->selection, 0);
        {
            const AnimationVmId id = static_cast<SceneAnimationFileView *>(
                scene->menuFile)->CreateVmId(1, 0, 23, 0);
            OptionsId(scene) = id.value;
        }
        ApplyTitleOptions(scene);
        SetConfigurationMenuState(menu, 1);
        // Opening delay also runs on the initialization frame.
    case 1:
        if (scene->time.current > 6)
        {
            SetConfigurationMenuState(menu, 2);
            RefreshSelection(scene, 17);
        }
        break;
    case 2:
        if (NavigateList(scene->selection))
        {
            QueueMenuSound(0, 10);
            RefreshSelection(scene, 7);
        }
        if (g_InputState.pressed & 0x102)
        {
            if (scene->selection.position.current != 4)
            {
                QueueMenuSound(0, 9);
                SetRow(scene->selection, 4);
                RefreshSelection(scene, 7);
                break;
            }
            goto LeaveOptions;
        }
        if (scene->selection.position.current == 1 &&
            reinterpret_cast<SecondaryDamageTimerView *>(&scene->time)->IsNewMultiple(60))
            QueueMenuSound(0, 2);

        if (MenuInputActive(0x40))
        {
            switch (scene->selection.position.current)
            {
            case 0:
                if (settings.musicVolume < 5) settings.musicVolume = 0;
                else settings.musicVolume -= 5;
                ApplyTitleOptions(scene);
                break;
            case 1:
                if (settings.effectVolume < 5) settings.effectVolume = 0;
                else settings.effectVolume -= 5;
                ApplyTitleOptions(scene);
                break;
            }
        }
        if (MenuInputActive(0x80))
        {
            switch (scene->selection.position.current)
            {
            case 0:
                settings.musicVolume += 5;
                if (settings.musicVolume > 100) settings.musicVolume = 100;
                ApplyTitleOptions(scene);
                break;
            case 1:
                settings.effectVolume += 5;
                if (settings.effectVolume > 100) settings.effectVolume = 100;
                ApplyTitleOptions(scene);
                break;
            }
        }
        if (g_InputState.pressed & 0x80001)
        {
            switch (scene->selection.position.current)
            {
            case 2:
                SignalSecondaryAnimationEvent(VmId(OptionsId(scene)), 6);
                QueueMenuSound(0, 7);
                SetConfigurationMenuState(menu, 4);
                break;
            case 3:
                settings.musicVolume = 100;
                settings.effectVolume = 80;
                settings.unknown1ea = 0;
                ApplyTitleOptions(scene);
                QueueMenuSound(0, 7);
                break;
            case 4:
            LeaveOptions:
                SignalSecondaryAnimationEvent(VmId(OptionsId(scene)), 6);
                QueueMenuSound(0, 9);
                SetConfigurationMenuState(menu, 4);
                break;
            }
        }
        break;
    case 3:
        break;
    case 4:
        if (scene->time.current >= 10)
        {
            switch (scene->selection.position.current)
            {
            case 2:
                SetConfigurationMenuPage(menu, 4);
                PushMenuSelection(&scene->selection);
                break;
            case 4:
                SetConfigurationMenuPage(menu, 1);
                PopMenuSelection(&scene->selection);
                break;
            }
        }
        break;
    }
    return 1;
}
