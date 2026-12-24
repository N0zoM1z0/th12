#include "TitleNameEntryFields.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "ReplayMenuSlotSave.hpp"
#include "MusicWaveRequest.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <new>

extern const char *g_SessionHostAssetTables[][16];
extern const char g_TitleMusicWaveFilename[];
int __stdcall PlaySessionMusic(int track, int index);

int __fastcall UpdateTitleState15(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    TitleNameEntryFields *fields = reinterpret_cast<TitleNameEntryFields *>(scene);
    char filename[64];
    switch (menu->state)
    {
    case 0:
        scene->selection.position.count = 25;
        scene->selection.wrapEnabled = 1;
        SelectTitleNameRow(scene->selection, 0);
        g_SessionHostAssetTable = g_SessionHostAssetTables[8];
        g_StageVariant = 8;
        g_NextStageVariant = 8;
        for (int number = 1; number <= 25; ++number)
        {
            sprintf(filename, g_ReplayMenuSlotFilename, number);
            scene->replays[number - 1] = LoadReplayMenuSlot(filename);
        }
        if (!FindAnimationVmById(g_RenderBatch, AnimationVmId(TitleNameSlot(scene, 99))))
        {
            const AnimationVmId id = static_cast<SceneAnimationFileView *>(scene->menuFile)->CreateVmId(99, 0, 23, 0);
            TitleNameSlot(scene, 99) = id.value;
            SignalAndExecuteAnimationEvent(AnimationVmId(TitleNameSlot(scene, 99)), 3);
        }
        {
            const AnimationVmId id = static_cast<SceneAnimationFileView *>(scene->menuFile)->CreateVmId(117, 0, 23, 0);
            TitleNameSlot(scene, 117) = id.value;
        }
        SetConfigurationMenuState(menu, 1);
        // Opening delay also runs on the setup frame.
    case 1:
        if (scene->time.current > 6)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        scene->selection.position.previous = scene->selection.position.current;
        if (TitleNameInput(0x10))
            MoveMenuSelection(&scene->selection, -1);
        if (TitleNameInput(0x20))
            MoveMenuSelection(&scene->selection, 1);
        if (scene->selection.position.previous != scene->selection.position.current)
            QueueMenuSound(0, 10);
        if (g_InputState.pressed & 0x102)
        {
            SetConfigurationMenuState(menu, 4);
            QueueMenuSound(0, 9);
        }
        else if (g_InputState.pressed & 0x80001)
        {
            fields->selectedReplay = scene->selection.position.current;
            InitializeTitleNameGrid(scene->selection5990);
            ReplaySessionView *replay = g_ReplaySession;
            _time64(&static_cast<ReplaySavePayloadHeaderView *>(replay->payload)->timestamp);
            static_cast<ReplaySavePayloadHeaderView *>(replay->payload)->variant = 8;
            fields->cursor = 0;
            fields->cursor = RestoreTitleName(fields, scene->selection5990);
            QueueMenuSound(0, 7);
            SetConfigurationMenuState(menu, 3);
        }
        break;
    case 3:
        MoveTitleNameGrid(scene->selection5990);
        if (g_InputState.pressed & 0x80001)
        {
            int key = scene->selection5990.position.current;
            if (key < 88)
            {
                if (fields->cursor < 8)
                {
                    fields->name[fields->cursor] = g_TitleNameCharacters[key];
                    if (++fields->cursor >= 8) scene->selection5990.position.SelectMenuItem(90);
                }
                else fields->name[fields->cursor - 1] = g_TitleNameCharacters[key];
            }
            else if (key == 88)
            {
                if (fields->cursor < 8)
                {
                    fields->name[fields->cursor] = ' ';
                    if (++fields->cursor >= 8) scene->selection5990.position.SelectMenuItem(90);
                }
                else fields->name[fields->cursor - 1] = ' ';
            }
            else if (key == 89)
            {
                if (!fields->cursor) break;
                fields->name[--fields->cursor] = ' ';
            }
            else if (key == 90)
            {
                QueueMenuSound(0, 18);
                sprintf(filename, g_ReplayMenuSlotFilename, scene->selection.position.current + 1);
                DeleteReplayMenuSlot(scene->replays[scene->selection.position.current]);
                SaveReplayMenuSlot(filename, fields->name, 0);
                int slot = scene->selection.position.current;
                scene->replays[slot] = LoadReplayMenuSlot(filename);
                strcpy(LastTitleName(), fields->name);
                SetConfigurationMenuState(menu, 2);
            }
            QueueMenuSound(0, 7);
        }
        if (g_InputState.pressed & 0x102)
        {
            if (fields->cursor)
            {
                QueueMenuSound(0, 9);
                fields->name[--fields->cursor] = ' ';
            }
            else SetConfigurationMenuState(menu, 2);
        }
        break;
    case 4:
        if (scene->time.current >= 6)
        {
            RetireTitleAnimationSlot(scene, 117);
            SignalSecondaryAnimationEvent(AnimationVmId(scene->exitVmId), 1);
            scene->exitVmId = 0;
            SetConfigurationMenuPage(menu, 1);
            PopMenuSelection(&scene->selection);
            ReplaySessionView *active = g_ReplaySession;
            if (active)
            {
                active->~ReplaySessionView();
                operator delete(active);
            }
            QueueMusicWaveRequest(0, g_TitleMusicWaveFilename);
            PlaySessionMusic(0, 0);
            for (int slot = 0; slot < 25; ++slot)
            {
                ReplaySessionView *replay = scene->replays[slot];
                if (replay)
                {
                    replay->~ReplaySessionView();
                    operator delete(replay);
                }
            }
            memset(scene->replays, 0, sizeof(scene->replays));
        }
        break;
    }
    return 1;
}
