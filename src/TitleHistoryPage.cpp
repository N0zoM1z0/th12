#include "TitleHistoryPage.hpp"
#include "TitleCardPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "MenuKeyboardSnapshot.hpp"
#include "StoredCardCategoryCount.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "SoundEffectEnqueue.hpp"
#include <string.h>

void __cdecl InitializeReplayStoredFlags();
extern unsigned char g_TitleHistoryKeys[256], g_TitleHistoryPreviousKeys[256];
extern unsigned char g_TitleHistoryPressedKeys[256];
extern unsigned int g_TitleHistoryUnlockProgress;
extern int g_TitleHistoryUnlockFrames;
extern const int g_TitleHistoryUnlockKeys[12];

namespace
{
struct HistoryRows
{
    unsigned char unknown000[0x670];
    unsigned int ids[10];
};
struct HistoryRuntime
{
    unsigned char unknown000[0x588];
    void *textFile;
};
typedef char HistoryLayout[(offsetof(HistoryRows, ids) == 0x670 &&
    offsetof(HistoryRuntime, textFile) == 0x588) ? 1 : -1];

__forceinline unsigned int &Slot(TitleSceneView *scene, int slot)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[slot];
}
__forceinline void SetRow(MenuSelectionView &selection, int value)
{
    int count = selection.position.count;
    if (count && value >= count) value = count - 1;
    selection.position.current = value;
}
__forceinline int CardPages(int category)
{
    return (CountStoredCardCategory(category) + 9) / 10 + 1;
}
__forceinline void CreateSlot(TitleSceneView *scene, int script)
{
    Slot(scene, script) = CreateSceneAnimationVmId(scene->menuFile, script, 23, 0, 0).value;
}
__forceinline void RetireSlot(TitleSceneView *scene, int script)
{
    SignalSecondaryAnimationEvent(AnimationVmId(Slot(scene, script)), 1);
    Slot(scene, script) = 0;
}
__forceinline void RetireRows(TitleSceneView *scene)
{
    unsigned int *ids = reinterpret_cast<HistoryRows *>(scene)->ids;
    for (int row = 0; row < 10; ++row)
        SignalSecondaryAnimationEvent(AnimationVmId(ids[row]), 1);
}

__forceinline void CheckHistoryUnlock()
{
    if (g_InputState.pressed & 0x80103)
    {
        g_TitleHistoryUnlockProgress = 0;
        g_TitleHistoryUnlockFrames = 0;
    }
    memcpy(g_TitleHistoryPreviousKeys, g_TitleHistoryKeys, 256);
    int backend = ReadMenuKeyboardSnapshot(g_TitleHistoryKeys);
    if (backend == 2)
    {
        memset(g_TitleHistoryPressedKeys, 0, 256);
        // Win32 A..Z virtual-key bytes to DirectInput scan-code positions.
        g_TitleHistoryPressedKeys[0x1e] = g_TitleHistoryKeys['A'];
        g_TitleHistoryPressedKeys[0x30] = g_TitleHistoryKeys['B'];
        g_TitleHistoryPressedKeys[0x2e] = g_TitleHistoryKeys['C'];
        g_TitleHistoryPressedKeys[0x20] = g_TitleHistoryKeys['D'];
        g_TitleHistoryPressedKeys[0x12] = g_TitleHistoryKeys['E'];
        g_TitleHistoryPressedKeys[0x22] = g_TitleHistoryKeys['G'];
        g_TitleHistoryPressedKeys[0x21] = g_TitleHistoryKeys['F'];
        g_TitleHistoryPressedKeys[0x23] = g_TitleHistoryKeys['H'];
        g_TitleHistoryPressedKeys[0x24] = g_TitleHistoryKeys['J'];
        g_TitleHistoryPressedKeys[0x17] = g_TitleHistoryKeys['I'];
        g_TitleHistoryPressedKeys[0x25] = g_TitleHistoryKeys['K'];
        g_TitleHistoryPressedKeys[0x32] = g_TitleHistoryKeys['M'];
        g_TitleHistoryPressedKeys[0x26] = g_TitleHistoryKeys['L'];
        g_TitleHistoryPressedKeys[0x31] = g_TitleHistoryKeys['N'];
        g_TitleHistoryPressedKeys[0x19] = g_TitleHistoryKeys['P'];
        g_TitleHistoryPressedKeys[0x18] = g_TitleHistoryKeys['O'];
        g_TitleHistoryPressedKeys[0x10] = g_TitleHistoryKeys['Q'];
        g_TitleHistoryPressedKeys[0x1f] = g_TitleHistoryKeys['S'];
        g_TitleHistoryPressedKeys[0x13] = g_TitleHistoryKeys['R'];
        g_TitleHistoryPressedKeys[0x14] = g_TitleHistoryKeys['T'];
        g_TitleHistoryPressedKeys[0x2f] = g_TitleHistoryKeys['V'];
        g_TitleHistoryPressedKeys[0x16] = g_TitleHistoryKeys['U'];
        g_TitleHistoryPressedKeys[0x11] = g_TitleHistoryKeys['W'];
        g_TitleHistoryPressedKeys[0x15] = g_TitleHistoryKeys['Y'];
        g_TitleHistoryPressedKeys[0x2d] = g_TitleHistoryKeys['X'];
        g_TitleHistoryPressedKeys[0x2c] = g_TitleHistoryKeys['Z'];
        memcpy(g_TitleHistoryKeys, g_TitleHistoryPressedKeys, 256);
    }
    if (backend == 1 || backend == 2)
    {
        for (int key = 0; key < 256; ++key)
            g_TitleHistoryPressedKeys[key] =
                (g_TitleHistoryPreviousKeys[key] ^ g_TitleHistoryKeys[key]) & g_TitleHistoryKeys[key];
        if (g_TitleHistoryUnlockProgress >= 12)
        {
            InitializeReplayStoredFlags();
            QueueMenuSound(0, 18);
            g_TitleHistoryUnlockProgress = 0;
        }
        else if (g_TitleHistoryPressedKeys[g_TitleHistoryUnlockKeys[g_TitleHistoryUnlockProgress]] & 0x80)
        {
            ++g_TitleHistoryUnlockProgress;
            g_TitleHistoryUnlockFrames = 0;
        }
        else
        {
            unsigned char pressed = 0;
            for (int key = 0; key < 57; key += 3)
                pressed |= g_TitleHistoryPressedKeys[key] | g_TitleHistoryPressedKeys[key+1] |
                    g_TitleHistoryPressedKeys[key+2];
            if (pressed & 0x80)
                g_TitleHistoryUnlockProgress = 0;
        }
    }
    if (++g_TitleHistoryUnlockFrames > 300)
    {
        g_TitleHistoryUnlockProgress = 0;
        g_TitleHistoryUnlockFrames = 0;
    }
}
}

int __stdcall UpdateTitleState10(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    MenuSelectionView &shot = scene->selection;
    MenuSelectionView &category = scene->selection100;
    MenuSelectionView &page = scene->selection1d8;
    switch (menu->state)
    {
    case 0:
        shot.position.count = 6;
        SetRow(shot, 0);
        category.position.count = 5;
        SetRow(category, 1);
        category.wrapEnabled = 1;
        page.position.count = CardPages(category.position.current);
        SetRow(page, 0);
        page.wrapEnabled = 1;
        if (!scene->exitVmId)
            scene->exitVmId = CreateSceneAnimationVmId(g_AsciiScene->transitionFile, 20, 23, 0, 0).value;
        CreateSlot(scene, 114);
        SetConfigurationMenuState(menu, 1);
        CreateSlot(scene, 193 + shot.position.current / 2);
        CreateSlot(scene, 196 + shot.position.current % 2);
        CreateSlot(scene, 198 + category.position.current);
        CreateSlot(scene, 206);
        CreateSlot(scene, 207);
        CreateSlot(scene, 208);
        CreateSlot(scene, 209);
        CreateSlot(scene, 203);
        CreateSlot(scene, 204);
        CreateSlot(scene, 205);
        CreateSlot(scene, 210);
        // Opening delay runs on the setup frame as well.
    case 1:
        if (scene->time.current > 6)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        shot.position.previous = shot.position.current;
        category.position.previous = category.position.current;
        page.position.previous = page.position.current;
        if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
        {
            MoveMenuSelection(&category, -1);
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 208)), 2);
        }
        if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
        {
            MoveMenuSelection(&category, 1);
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 209)), 2);
        }
        if (category.position.previous != category.position.current)
        {
            QueueMenuSound(0, 10);
            RetireTitleAnimationSlot(scene, 198 + category.position.previous);
            CreateTitleAnimationSlot(scene, 198 + category.position.current);
            if (page.position.current > 0)
            {
                SetRow(page, 1);
                RefreshTitleCardPage(scene);
            }
            page.position.count = CardPages(category.position.current);
        }
        if ((g_InputState.pressed & 0x40) || (g_InputState.repeat & 0x40))
        {
            MoveMenuSelection(&shot, -1);
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 206)), 2);
        }
        if ((g_InputState.pressed & 0x80) || (g_InputState.repeat & 0x80))
        {
            MoveMenuSelection(&shot, 1);
            SignalAndExecuteAnimationEvent(AnimationVmId(Slot(scene, 207)), 2);
        }
        if (shot.position.previous != shot.position.current)
        {
            QueueMenuSound(0, 10);
            if (shot.position.previous / 2 != shot.position.current / 2)
            {
                RetireTitleAnimationSlot(scene, 193 + shot.position.previous / 2);
                CreateTitleAnimationSlot(scene, 193 + shot.position.current / 2);
            }
            RetireTitleAnimationSlot(scene, 196 + shot.position.previous % 2);
            CreateTitleAnimationSlot(scene, 196 + shot.position.current % 2);
            if (page.position.current > 0)
                RefreshTitleCardPage(scene);
        }
        if (g_InputState.pressed & 0x80001)
        {
            if (page.position.current == 0)
            {
                unsigned int *ids = reinterpret_cast<HistoryRows *>(scene)->ids;
                for (int row = 0; row < 10; ++row)
                    ids[row] = CreateSceneAnimationVmId(
                        reinterpret_cast<HistoryRuntime *>(&g_MainRuntime)->textFile,
                        25 + row, 23, 0, 0).value;
            }
            MoveMenuSelection(&page, 1);
            if (page.position.current == 0) RetireRows(scene);
            else RefreshTitleCardPage(scene);
            QueueMenuSound(0, 7);
        }
        if (category.position.current == 4 && shot.position.current == 2)
            CheckHistoryUnlock();
        if (g_InputState.pressed & 0x102)
        {
            SetConfigurationMenuState(menu, 3);
            QueueMenuSound(0, 9);
            RetireSlot(scene, 198 + category.position.current);
            RetireSlot(scene, 196 + shot.position.current % 2);
            RetireSlot(scene, 193 + shot.position.current / 2);
            RetireSlot(scene, 206);
            RetireSlot(scene, 207);
            RetireSlot(scene, 208);
            RetireSlot(scene, 209);
            RetireSlot(scene, 203);
            RetireSlot(scene, 204);
            RetireSlot(scene, 205);
            RetireSlot(scene, 210);
            RetireRows(scene);
        }
        break;
    case 3:
        if (scene->time.current >= 6)
        {
            RetireTitleAnimationSlot(scene, 114);
            SignalSecondaryAnimationEvent(AnimationVmId(scene->exitVmId), 1);
            scene->exitVmId = 0;
            SetConfigurationMenuPage(menu, 1);
            PopMenuSelection(&shot);
        }
        break;
    }
    return 1;
}
