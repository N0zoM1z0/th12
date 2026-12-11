#include "TitleStageSelection.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "MenuKeyboardSnapshot.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SceneAnimationFactory.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneTransitionCreation.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostState.hpp"
#include "SessionMusicFade.hpp"
#include "SoundEffectEnqueue.hpp"

extern int g_TitlePracticeStageIndex;
extern unsigned char g_TitlePracticeKeyboardKeys[256];
extern int g_SecondaryActorDifficulty;
extern const char *g_SessionHostAssetTables[8][16];

namespace
{
// This field is in the existing session-settings storage. Its precise
// gameplay interpretation beyond the numeric-key selection is still open.
struct TitlePracticeSettingsView
{
    unsigned char unknown000[0xac];
    int numberKeySelection;
};
typedef char TitlePracticeSettingsLayout[
    offsetof(TitlePracticeSettingsView, numberKeySelection) == 0xac ? 1 : -1];

__forceinline void RestoreStageSelection(MenuSelectionView &selection, int saved)
{
    int count = selection.position.count;
    if (count)
    {
        if (saved >= count) saved = count - 1;
        else if (saved < 0) saved = 0;
    }
    selection.position.current = saved;
}

__forceinline void SelectPracticeNumber()
{
    TitlePracticeSettingsView *settings =
        reinterpret_cast<TitlePracticeSettingsView *>(&g_SessionSettings);
    settings->numberKeySelection = 0;
    // Preserve the original decision on the helper's return value. The
    // zero result tests VK_1..VK_9, and nonzero tests DIK_1..DIK_9,
    // even when the helper reports the Win32 keyboard backend as 2.
    int result = ReadMenuKeyboardSnapshot(g_TitlePracticeKeyboardKeys);
    if (!result)
    {
        if (g_TitlePracticeKeyboardKeys[0x31] & 0x80) settings->numberKeySelection = 1;
        else if (g_TitlePracticeKeyboardKeys[0x32] & 0x80) settings->numberKeySelection = 2;
        else if (g_TitlePracticeKeyboardKeys[0x33] & 0x80) settings->numberKeySelection = 3;
        else if (g_TitlePracticeKeyboardKeys[0x34] & 0x80) settings->numberKeySelection = 4;
        else if (g_TitlePracticeKeyboardKeys[0x35] & 0x80) settings->numberKeySelection = 5;
        else if (g_TitlePracticeKeyboardKeys[0x36] & 0x80) settings->numberKeySelection = 6;
        else if (g_TitlePracticeKeyboardKeys[0x37] & 0x80) settings->numberKeySelection = 7;
        else if (g_TitlePracticeKeyboardKeys[0x38] & 0x80) settings->numberKeySelection = 8;
        else if (g_TitlePracticeKeyboardKeys[0x39] & 0x80) settings->numberKeySelection = 9;
    }
    else
    {
        if (g_TitlePracticeKeyboardKeys[0x02] & 0x80) settings->numberKeySelection = 1;
        else if (g_TitlePracticeKeyboardKeys[0x03] & 0x80) settings->numberKeySelection = 2;
        else if (g_TitlePracticeKeyboardKeys[0x04] & 0x80) settings->numberKeySelection = 3;
        else if (g_TitlePracticeKeyboardKeys[0x05] & 0x80) settings->numberKeySelection = 4;
        else if (g_TitlePracticeKeyboardKeys[0x06] & 0x80) settings->numberKeySelection = 5;
        else if (g_TitlePracticeKeyboardKeys[0x07] & 0x80) settings->numberKeySelection = 6;
        else if (g_TitlePracticeKeyboardKeys[0x08] & 0x80) settings->numberKeySelection = 7;
        else if (g_TitlePracticeKeyboardKeys[0x09] & 0x80) settings->numberKeySelection = 8;
        else if (g_TitlePracticeKeyboardKeys[0x0a] & 0x80) settings->numberKeySelection = 9;
    }
}
}

int __stdcall UpdateTitleState8(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    MenuSelectionView &selection = scene->selection;
    unsigned int *ids = reinterpret_cast<unsigned int *>(scene->unknown2c8);
    switch (menu->state)
    {
    case 0:
        selection.position.count = 6;
        RestoreStageSelection(selection, g_TitlePracticeStageIndex);
        ids[118] = CreateSceneAnimationVmId(scene->menuFile, 118, 23, 0, 0).value;
        ids[120] = CreateSceneAnimationVmId(scene->menuFile, 120, 23, 0, 0).value;
        SetConfigurationMenuState(menu, 1);
        // The opening delay is checked on the setup frame as well.
    case 1:
        if (scene->time.current > 10)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        selection.position.previous = selection.position.current;
        if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
            MoveMenuSelection(&selection, -1);
        if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
            MoveMenuSelection(&selection, 1);
        if (selection.position.previous != selection.position.current)
            QueueMenuSound(0, 10);
        if (g_InputState.pressed & 0x102)
        {
            SetConfigurationMenuState(menu, 4);
            QueueMenuSound(0, 9);
            g_TitlePracticeStageIndex = selection.position.current;
        }
        else if (g_InputState.pressed & 0x80001)
        {
            ScoreRecordingWorkspaceView *workspace =
                static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
            StoredCharacterRecordView &record = workspace->records[
                g_SessionHostSecondarySelection + 2 * g_SessionHostPrimarySelection];
            int sound;
            if (!record.stages[g_SecondaryActorDifficulty][selection.position.current].available)
                sound = 17;
            else
            {
                SetConfigurationMenuState(menu, 3);
                sound = 7;
            }
            QueueMenuSound(0, sound);
            g_TitlePracticeStageIndex = selection.position.current;
            SelectPracticeNumber();
        }
        break;
    case 3:
        if (scene->time.current == 10)
        {
            ShowSessionTransitionOverlay(480.0f, 392.0f);
            CreateStageTransition(5, 32, 0, 0, 0, 59);
        }
        if (scene->time.current >= 40)
        {
            PushMenuSelection(&selection);
            SetConfigurationMenuPage(menu, 2);
            unsigned int stage = selection.position.current + 1;
            g_SessionHostAssetTable = g_SessionHostAssetTables[stage];
            g_StageVariant = stage;
            g_NextStageVariant = stage;
            QueueSessionMusicFade(6.0f);
            reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode = 7;
        }
        break;
    case 4:
        if (scene->time.current >= 6)
        {
            RetireTitleAnimationSlot(scene, 118);
            RetireTitleAnimationSlot(scene, 120);
            SetConfigurationMenuPage(menu, 7);
            PopMenuSelection(&selection);
        }
        break;
    }
    return 1;
}
