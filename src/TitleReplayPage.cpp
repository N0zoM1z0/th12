#include "TitleReplayPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "TitleReplaySlotScan.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "MenuJoystick.hpp"
#include "RuntimeWorkerStart.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "AsciiSceneLifetime.hpp"
#include "AnimationVmEvents.hpp"
#include "InputBackend.hpp"
#include "ReplayStartup.hpp"
#include "ReplayMenuSlotRead.hpp"
#include "MainRuntime.hpp"
#include "SessionHostState.hpp"
#include "SessionMusicFade.hpp"
#include "SoundEffectEnqueue.hpp"

extern int g_TitleSavedReplaySlot;
extern int g_RuntimeTitleEntrySelection;
extern int g_SecondaryActorDifficulty;
extern const char *g_SessionHostAssetTables[8][16];

namespace
{
struct TitleReplayPageFields
{
    unsigned char unknown000[0x5a74];
    int scanProgress, selectedReplay, selectedStage;
    ReplaySessionView *replays[100];
    void *pendingStorage;
    int musicDelay;
    unsigned int flags;
};
typedef char TitleReplayPageLayout[(offsetof(TitleReplayPageFields,replays)==offsetof(TitleSceneView,replays) &&
    offsetof(TitleReplayPageFields,flags)==0x5c18)?1:-1];

__forceinline void MoveReplaySelection(MenuSelectionView *selection, unsigned int up, unsigned int down)
{
    if ((g_InputState.pressed & up) || (g_InputState.repeat & up))
        MoveMenuSelection(selection, -1);
    if ((g_InputState.pressed & down) || (g_InputState.repeat & down))
        MoveMenuSelection(selection, 1);
}
}

unsigned int __cdecl TitleReplayScanWorker()
{
    ScanTitleReplaySlots();
    return 0;
}

int __stdcall UpdateTitleState11(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    TitleReplayPageFields *page = reinterpret_cast<TitleReplayPageFields *>(scene);
    unsigned int *ids = reinterpret_cast<unsigned int *>(scene->unknown2c8);
    MenuSelectionView &row = scene->selection;
    MenuSelectionView &group = scene->selection1d8;
    switch (menu->state)
    {
    case 0:
    {
        int saved = g_TitleSavedReplaySlot;
        row.position.count = 25;
        SelectMenuItem(saved % 25, &row.position);
        group.position.count = 3;
        SelectMenuItem(saved / 25, &group.position);
        group.wrapEnabled = 1;
        g_TitleSavedReplaySlot = 0;
        if (!scene->exitVmId)
            scene->exitVmId = CreateSceneAnimationVmId(g_AsciiScene->transitionFile, 20, 23, 0, 0).value;
        CreateTitleAnimationSlot(scene, 113);
        SetConfigurationMenuState(menu, 1);
        memset(scene->replays, 0, sizeof(scene->replays));
        page->flags &= ~12u;
        page->scanProgress = 0;
        StartRuntimeWorker(&scene->worker, reinterpret_cast<RuntimeWorkerRoutine>(TitleReplayScanWorker), scene);
        if (!FindAnimationVmById(g_RenderBatch, AnimationVmId(ids[99])))
        {
            CreateTitleAnimationSlot(scene, 99);
            SignalAndExecuteAnimationEvent(AnimationVmId(ids[99]), 3);
        }
        // The opening delay also runs on the setup frame.
    }
    case 1:
        if (scene->time.current > 6)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
    {
        row.position.previous = row.position.current;
        group.position.previous = group.position.current;
        MoveReplaySelection(&row, 0x10, 0x20);
        MoveReplaySelection(&group, 0x40, 0x80);
        if (group.position.current != group.position.previous) QueueMenuSound(0, 10);
        if (row.position.current != row.position.previous) QueueMenuSound(0, 10);
        if (g_InputState.pressed & 0x102)
        {
            SetConfigurationMenuState(menu, 5);
            QueueMenuSound(0, 9);
            page->flags |= 4;
        }
        else if (g_InputState.pressed & 0x80001)
        {
            int slot = group.position.current * 25 + row.position.current;
            if (scene->replays[slot])
            {
                SetConfigurationMenuState(menu, 4);
                page->selectedReplay = group.position.current * 25 + row.position.current;
                PushMenuSelection(&row);
                QueueMenuSound(0, 7);
                row.position.count = 7;
                row.position.current = row.position.count && row.position.count < 1 ? row.position.count - 1 : 0;
                for (int stage = 0; stage < 7; ++stage)
                    if (!reinterpret_cast<ReplayPreparationCursorView *>(&scene->replays[page->selectedReplay]->cursors[stage+1])->stage)
                        row.excluded[row.excludedCount++] = stage;
                MoveMenuSelection(&row, -1);
                MoveMenuSelection(&row, 1);
            }
        }
        break;
    }
    case 4:
        if (scene->time.current >= 15)
        {
            row.position.previous = row.position.current;
            MoveReplaySelection(&row, 0x10, 0x20);
            if (row.position.current != row.position.previous) QueueMenuSound(0, 10);
            if (g_InputState.pressed & 0x102)
            {
                PopMenuSelection(&row);
                row.position.count = 25;
                row.excludedCount = 0;
                SetConfigurationMenuState(menu, 2);
                QueueMenuSound(0, 9);
            }
            else if (g_InputState.pressed & 0x80001)
            {
                page->selectedStage = row.position.current;
                SetConfigurationMenuState(menu, 3);
                page->flags |= 4;
            }
        }
        break;
    case 3:
        if (scene->time.current == 2)
        {
            CreateStageTransition(5, 32, 0, 0, 0, 59);
            ShowSessionTransitionOverlay(480.0f, 392.0f);
        }
        if (scene->time.current >= 32 && (page->flags & 8))
        {
            SetConfigurationMenuPage(menu, 2);
            int stage = page->selectedStage + 1;
            g_SessionHostAssetTable = g_SessionHostAssetTables[stage];
            g_StageVariant = stage;
            g_NextStageVariant = stage;
            QueueSessionMusicFade(6.0f);
            reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode = 13;
            ReplaySessionView *replay = scene->replays[page->selectedReplay];
            strcpy(g_ReplaySessionFilename, reinterpret_cast<ReplaySlotReaderFieldsView *>(replay)->filename);
            ReplayStartupPayloadView *payload = static_cast<ReplayStartupPayloadView *>(replay->payload);
            g_SessionHostPrimarySelection = payload->primarySelection;
            g_SessionHostSecondarySelection = payload->secondarySelection;
            g_RuntimeTitleEntrySelection = 2;
            g_SecondaryActorDifficulty = payload->difficulty;
            g_TitleSavedReplaySlot = page->selectedReplay;
        }
        break;
    case 5:
        if (scene->time.current >= 6 && (page->flags & 8))
        {
            for (int i = 0; i < 100; ++i)
                delete scene->replays[i];
            memset(scene->replays, 0, sizeof(scene->replays));
            SignalSecondaryAnimationEvent(AnimationVmId(ids[113]), 1);
            ids[113] = 0;
            SignalSecondaryAnimationEvent(AnimationVmId(scene->exitVmId), 1);
            scene->exitVmId = 0;
            SetConfigurationMenuPage(menu, 1);
            PopMenuSelection(&row);
        }
        break;
    }
    return 1;
}
