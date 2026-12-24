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
__forceinline void SetRow(MenuSelectionView &selection, int row)
{
    int count = selection.position.count;
    if (count && row >= count) row = count - 1;
    selection.position.current = row;
}
__forceinline void RefreshSelection(TitleSceneView *scene, short baseEvent)
{
    SignalAndExecuteAnimationEvent(AnimationVmId(OptionsId(scene)), 3);
    SignalSecondaryAnimationEvent(AnimationVmId(OptionsId(scene)),
        static_cast<short>(scene->selection.position.current + baseEvent));
    HighlightTitleOptions(scene);
}
}

int __stdcall UpdateTitleState3(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    MenuSelectionView &selection = scene->selection;
    TitleOptionsSettingsView &settings =
        *reinterpret_cast<TitleOptionsSettingsView *>(&g_MainRuntime);
    switch (menu->state)
    {
    case 0:
        selection.position.count = 5;
        SetRow(selection, 0);
        OptionsId(scene) = static_cast<SceneAnimationFileView *>(scene->menuFile)->CreateVmId(1, 0, 23, 0).value;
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
        selection.position.previous = selection.position.current;
        if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
            MoveMenuSelection(&selection, -1);
        if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
            MoveMenuSelection(&selection, 1);
        if (selection.position.previous != selection.position.current)
        {
            QueueMenuSound(0, 10);
            RefreshSelection(scene, 7);
        }
        if (g_InputState.pressed & 0x102)
        {
            if (selection.position.current != 4)
            {
                QueueMenuSound(0, 9);
                SetRow(selection, 4);
                RefreshSelection(scene, 7);
                return 1;
            }
            SignalSecondaryAnimationEvent(AnimationVmId(OptionsId(scene)), 6);
            QueueMenuSound(0, 9);
            SetConfigurationMenuState(menu, 4);
            return 1;
        }
        if (selection.position.current == 1 &&
            reinterpret_cast<SecondaryDamageTimerView *>(&scene->time)->IsNewMultiple(60))
            QueueMenuSound(0, 2);

        if ((g_InputState.pressed & 0x40) || (g_InputState.repeat & 0x40))
        {
            switch (selection.position.current)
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
        if ((g_InputState.pressed & 0x80) || (g_InputState.repeat & 0x80))
        {
            switch (selection.position.current)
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
            switch (selection.position.current)
            {
            case 2:
                SignalSecondaryAnimationEvent(AnimationVmId(OptionsId(scene)), 6);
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
                SignalSecondaryAnimationEvent(AnimationVmId(OptionsId(scene)), 6);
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
            if (selection.position.current == 2)
            {
                SetConfigurationMenuPage(menu, 4);
                PushMenuSelection(&selection);
            }
            else if (selection.position.current == 4)
            {
                SetConfigurationMenuPage(menu, 1);
                PopMenuSelection(&selection);
            }
        }
        break;
    }
    return 1;
}
