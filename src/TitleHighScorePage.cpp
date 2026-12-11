#include "TitleNameEntryFields.hpp"
#include "TitleAnimationSlotCreation.hpp"
#include "TitleAnimationSlotControl.hpp"
#include "SceneAnimationFactory.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MusicWaveRequest.hpp"
#include "StageTween.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <string.h>

extern int g_SecondaryActorDifficulty;
extern const char *g_SessionHostAssetTables[][16];
int __stdcall InsertPauseContinueScore(unsigned char *);
int __stdcall PlaySessionMusic(int track, int index);

namespace
{
__forceinline void CreateNameSlot(TitleSceneView *scene, int script)
{
    TitleNameSlot(scene, script) = CreateSceneAnimationVmId(scene->menuFile,
        script, 23, 0, 0).value;
}
__forceinline StoredCharacterRecordView *CurrentNameRecord()
{
    return &static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace)->
        records[g_SessionHostPrimarySelection * 2 + g_SessionHostSecondarySelection];
}
}

int __stdcall UpdateTitleState14(TitleSceneView *scene)
{
    MenuJoystickView *menu = reinterpret_cast<MenuJoystickView *>(scene);
    TitleNameEntryFields *fields = reinterpret_cast<TitleNameEntryFields *>(scene);
    MenuSelectionView &selection = scene->selection;
    MenuSelectionView &grid = scene->selection5990;
    switch (menu->state)
    {
    case 0:
    {
        selection.position.count = 30;
        QueueMusicWaveRequest(0, g_TitleResultMusicFilename);
        PlaySessionMusic(0, 17);
        if (!scene->exitVmId)
            scene->exitVmId = CreateSceneAnimationVmId(g_AsciiScene->transitionFile,
                20, 23, 0, 0).value;
        CreateNameSlot(scene, 116);
        SetConfigurationMenuState(menu, 1);
        CreateNameSlot(scene, 193 + g_SessionHostPrimarySelection);
        CreateNameSlot(scene, 196 + g_SessionHostSecondarySelection);
        CreateNameSlot(scene, 198 + g_SecondaryActorDifficulty);
        if (!FindAnimationVmById(g_RenderBatch, AnimationVmId(TitleNameSlot(scene, 99))))
        {
            CreateTitleAnimationSlot(scene, 99);
            SignalAndExecuteAnimationEvent(AnimationVmId(TitleNameSlot(scene, 99)), 3);
        }
        g_StageVariant = 8;
        g_NextStageVariant = 8;
        g_SessionHostAssetTable = g_SessionHostAssetTables[8];
        int rank = InsertPauseContinueScore(reinterpret_cast<unsigned char *>(CurrentNameRecord()));
        g_SessionHostAssetTable = g_SessionHostAssetTables[0];
        g_StageVariant = 0;
        g_NextStageVariant = 0;
        if (rank < 0)
        {
            int count = selection.position.count;
            selection.position.current = !count ? -1 : count < 0 ? count - 1 : 0;
            fields->committed = 1;
        }
        else
        {
            SetStageTimer(&scene->time, 0);
            selection.wrapEnabled = 1;
            SelectMenuItem(rank, &selection.position);
            InitializeTitleNameGrid(grid);
            fields->cursor = RestoreTitleName(fields, grid);
            fields->committed = 0;
        }
        // Opening delay runs on the setup frame.
    }
    case 1:
        if (scene->time.current > 6)
            SetConfigurationMenuState(menu, 2);
        break;
    case 2:
        if (!fields->committed)
            MoveTitleNameGrid(grid);
        if (g_InputState.pressed & 0x80001)
        {
            if (!fields->committed)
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
                    if (!fields->cursor) return 1;
                    fields->name[--fields->cursor] = ' ';
                }
                else if (key == 90)
                {
                    strcpy(CurrentNameRecord()->entries[g_SecondaryActorDifficulty]
                        [selection.position.current].name, fields->name);
                    strcpy(LastTitleName(), fields->name);
                    SetConfigurationMenuState(menu, 3);
                }
            }
            else SetConfigurationMenuState(menu, 3);
            QueueMenuSound(0, 7);
        }
        if (g_InputState.pressed & 0x102)
        {
            if (fields->committed)
            {
                SetConfigurationMenuState(menu, 3);
                QueueMenuSound(0, 7);
            }
            else if (fields->cursor)
            {
                QueueMenuSound(0, 9);
                fields->name[--fields->cursor] = ' ';
            }
        }
        break;
    case 3:
        if (scene->time.current >= 6)
        {
            RetireTitleAnimationSlot(scene, 116);
            RetireTitleAnimationSlot(scene, 193 + g_SessionHostPrimarySelection);
            RetireTitleAnimationSlot(scene, 196 + g_SessionHostSecondarySelection);
            RetireTitleAnimationSlot(scene, 198 + g_SecondaryActorDifficulty);
            SetConfigurationMenuPage(menu, 15);
        }
        break;
    }
    return 1;
}
