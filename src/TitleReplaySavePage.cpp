#include "TitleNameEntryFields.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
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
    MenuSelectionView &selection = scene->selection;
    MenuSelectionView &grid = scene->selection5990;
    char filename[64];
    switch (menu->state)
    {
    case 0:
        selection.position.count = 25;
        selection.wrapEnabled = 1;
        SelectTitleNameRow(selection, 0);
        g_SessionHostAssetTable = g_SessionHostAssetTables[8];
        g_StageVariant = 8;
        g_NextStageVariant = 8;
        for (int slot = 0; slot < 25; ++slot)
        {
            sprintf(filename, g_ReplayMenuSlotFilename, slot + 1);
            scene->replays[slot] = LoadReplayMenuSlot(filename);
        }
        if (!FindAnimationVmById(g_RenderBatch, AnimationVmId(TitleNameSlot(scene, 99))))
        {
            TitleNameSlot(scene, 99) = CreateSceneAnimationVmId(scene->menuFile, 99, 23, 0, 0).value;
            SignalAndExecuteAnimationEvent(AnimationVmId(TitleNameSlot(scene, 99)), 3);
        }
        TitleNameSlot(scene, 117) = CreateSceneAnimationVmId(scene->menuFile, 117, 23, 0, 0).value;
        SetConfigurationMenuState(menu, 1);
        // Opening delay also runs on the setup frame.
    case 1:
        if (scene->time.current > 6)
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
        }
        else if (g_InputState.pressed & 0x80001)
        {
            fields->selectedReplay = selection.position.current;
            InitializeTitleNameGrid(grid);
            ReplaySessionView *replay = g_ReplaySession;
            _time64(&static_cast<ReplaySavePayloadHeaderView *>(replay->payload)->timestamp);
            static_cast<ReplaySavePayloadHeaderView *>(replay->payload)->variant = 8;
            fields->cursor = 0;
            fields->cursor = RestoreTitleName(fields, grid);
            QueueMenuSound(0, 7);
            SetConfigurationMenuState(menu, 3);
        }
        break;
    case 3:
        MoveTitleNameGrid(grid);
        if (g_InputState.pressed & 0x80001)
        {
            int key = grid.position.current;
            if (key < 88)
            {
                if (fields->cursor < 8)
                {
                    fields->name[fields->cursor] = g_TitleNameCharacters[key];
                    if (++fields->cursor >= 8) SelectMenuItem(90, &grid.position);
                }
                else fields->name[fields->cursor - 1] = g_TitleNameCharacters[key];
            }
            else if (key == 88)
            {
                if (fields->cursor < 8)
                {
                    fields->name[fields->cursor] = ' ';
                    if (++fields->cursor >= 8) SelectMenuItem(90, &grid.position);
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
                sprintf(filename, g_ReplayMenuSlotFilename, selection.position.current + 1);
                DeleteReplayMenuSlot(scene->replays[selection.position.current]);
                SaveReplayMenuSlot(filename, fields->name, 0);
                int slot = selection.position.current;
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
            PopMenuSelection(&selection);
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
