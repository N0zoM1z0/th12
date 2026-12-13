#include "ReplayPauseDrawing.hpp"
#include "ReplayMenuSlotSave.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "AsciiSceneLifetime.hpp"
#include "AnimationVmBindings.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "SessionHostState.hpp"
#include "TitleReplayDrawingData.hpp"
#include "TitleDrawingData.hpp"
#include <time.h>

extern const char g_TitleNameCharacters[];

void __stdcall DrawReplayNameKeyboard(SessionReplayOwnerView *self, CameraVector position)
{
    ReplayPauseStateFieldsView &fields = *reinterpret_cast<ReplayPauseStateFieldsView *>(self);
    g_AsciiScene->QueueTextFormat(&position, g_TitleNameTextFormat, fields.name);
    position.x = static_cast<float>(position.x + fields.nameLength * 9);
    if (fields.nameLength == 8)
        position.x = static_cast<float>(position.x - 9.0);
    AsciiSceneView *ascii = g_AsciiScene;
    ascii->selectedIndex = 0xffffff00u;
    ascii->QueueTextFormat(&position, g_TitleNameCursorFormat);
    ascii = g_AsciiScene;
    ascii->selectedIndex = -1;
    // Native cursor cleanup restores the escaped by-value position before
    // constructing the independent keyboard grid coordinates.
    position.x = 48.0f;

    CameraVector keyPosition = {112.0f, 320.0f, 0.0f};
    for (int key = 0; key < 91; ++key)
    {
        ascii = g_AsciiScene;
        ascii->selectedIndex = fields.second.position.current == key ?
            0xffffff00u : 0xff808080u;
        int character;
        if (key < 88)
            character = g_TitleNameCharacters[key];
        else if (key == 88)
            character = 0x81;
        else
            character = key == 89 ? 0x7f : 0x80;
        ascii->QueueTextFormat(&keyPosition, g_TitleNameCharacterFormat, character);
        const unsigned int column = static_cast<unsigned int>(key) % 13;
        if (column == 12)
        {
            keyPosition.x = 112.0f;
            keyPosition.y = static_cast<float>(keyPosition.y + 16.0);
        }
        else
            keyPosition.x = static_cast<float>(keyPosition.x + 18.0);
    }
    ascii = g_AsciiScene;
    ascii->selectedIndex = -1;
}

extern int g_SecondaryActorDifficulty;
extern unsigned int g_StageVariant;

// Distinct native format strings, shared only where the target shares them.
extern const char g_PauseReplaySlotFormat[] =
    "No.%.2d %s %.2d/%.2d/%.2d %s %s %s";
extern const char g_PauseReplayEmptySlotFormat[] =
    "No.%.2d -------- --/--/-- ------- - St-";
extern const char g_PauseReplayCurrentFormat[] =
    "No.%.2d          %.2d/%.2d/%.2d %s %s %s";
extern const char g_PauseScoreHeading[] = "            Score Ranking!!";
extern const char g_PauseScoreDatedFormat[] =
    "%2d %s %.9ld%d %.2d/%.2d/%.2d %s";
extern const char g_PauseScoreUndatedFormat[] =
    "%2d %s %.9ld%d --/--/-- Stage -";

namespace
{
__forceinline unsigned int &TextStyle(AsciiSceneView *ascii)
{
    return *reinterpret_cast<unsigned int *>(ascii->unknown18f94);
}
}

int __stdcall DrawReplayPauseMenu(SessionReplayOwnerView *self)
{
    ReplayPauseStateFieldsView &fields = *reinterpret_cast<ReplayPauseStateFieldsView *>(self);
    AsciiSceneView *ascii = g_AsciiScene;
    RenderBatchView *renderer = g_RenderBatch;
    TextStyle(ascii) = 1;

    SceneAnimationVmView *background = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, fields.backgroundId));
    if (!background)
        fields.backgroundId.value = 0;
    else
    {
        background = reinterpret_cast<SceneAnimationVmView *>(
            FindAnimationVmById(renderer, fields.backgroundId));
        if (!background)
            fields.backgroundId.value = 0;
        SceneAnimationVmView *child = 0;
        for (SceneVmNodeView *node = &background->drawNode; node; node = node->next)
        {
            if (node->vm->scriptId == 0x4f)
            {
                child = node->vm;
                break;
            }
        }
        if (child)
            reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime)->overlayVm->color =
                child->color | 0xff000000u;
    }

    switch (fields.mode)
    {
    case 9: case 16: case 23:
    {
        CameraVector position = {48.0f, 64.0f, 0.0f};
        ReplaySessionView **slot = fields.replays;
        for (int row = 0; row < 25; )
        {
            ascii->selectedIndex = fields.first.position.current == row ? 0xffffff00u : 0xff808080u;
            if (*slot)
            {
                ReplaySavePayloadHeaderView *header =
                    static_cast<ReplaySavePayloadHeaderView *>((*slot)->payload);
                tm *date = _localtime64(&header->timestamp);
                ascii = g_AsciiScene;
                ascii->QueueTextFormat(&position, g_PauseReplaySlotFormat, ++row,
                    header->name, date->tm_year % 100, date->tm_mon + 1, date->tm_mday,
                    g_TitleReplayPlayerNames[header->secondarySelection + 2 * header->primarySelection],
                    g_TitleReplayDifficultyNames[header->difficulty + 5],
                    g_TitleReplayStageNames[header->variant]);
            }
            else
                ascii->QueueTextFormat(&position, g_PauseReplayEmptySlotFormat, ++row);
            ++slot;
            position.y = static_cast<float>(position.y + 15.0);
            ascii = g_AsciiScene;
        }
        ascii->selectedIndex = -1;
        break;
    }
    case 10: case 17: case 24:
    {
        CameraVector position;
        int time = fields.firstTime.current;
        int row = fields.first.position.current;
        position.z = 0.0f;
        if (time < 10)
        {
            double start = row * 15.0 + 64.0;
            position.y = static_cast<float>(start + (224.0 - start) * time / 10.0);
        }
        else
            position.y = 224.0f;
        position.x = 102.0f;
        DrawReplayNameKeyboard(self, position);

        position.x = 48.0f;
        ReplaySavePayloadHeaderView *header = static_cast<ReplaySavePayloadHeaderView *>(g_ReplaySession->payload);
        tm *date = _localtime64(&header->timestamp);
        ascii = g_AsciiScene;
        ascii->QueueTextFormat(&position, g_PauseReplayCurrentFormat, ++row,
            date->tm_year % 100, date->tm_mon + 1, date->tm_mday,
            g_TitleReplayPlayerNames[header->secondarySelection + 2 * header->primarySelection],
            g_TitleReplayDifficultyNames[header->difficulty + 5],
            g_TitleReplayStageNames[g_StageVariant]);
        ascii = g_AsciiScene;
        break;
    }
    case 18: case 25:
    {
        CameraVector position = {48.0f, 64.0f, 0.0f};
        int selected = fields.first.position.current;
        ascii->QueueTextFormat(&position, g_PauseScoreHeading);
        position.y = static_cast<float>(selected * 18.0 + 96.0);
        position.x = 75.0f;
        if (!fields.unknown1f8)
            DrawReplayNameKeyboard(self, position);
        else
            selected = -1;

        position.x = 48.0f;
        position.y = 96.0f;
        for (int row = 0; row < 10; )
        {
            ascii = g_AsciiScene;
            ScoreRecordingWorkspaceView *workspace = reinterpret_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace);
            ascii->selectedIndex = row == selected ? 0xffffff00u : 0xff808080u;
            StoredCharacterRecordView &bank =
                workspace->records[g_SessionHostSecondarySelection + 2 * g_SessionHostPrimarySelection];
            int difficulty = g_SecondaryActorDifficulty;
            if (bank.entries[difficulty][row].timestamp)
            {
                tm *date = _localtime64(&bank.entries[difficulty][row].timestamp);
                StoredCharacterRecordView &liveBank =
                    reinterpret_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace)->
                        records[g_SessionHostSecondarySelection + 2 * g_SessionHostPrimarySelection];
                StoredScoreEntryView &entry = liveBank.entries[g_SecondaryActorDifficulty][row];
                ascii = g_AsciiScene;
                ascii->QueueTextFormat(&position, g_PauseScoreDatedFormat, ++row,
                    entry.name, static_cast<long>(entry.score), entry.rank, date->tm_year % 100,
                    date->tm_mon + 1, date->tm_mday, g_TitleStageNames[entry.stage]);
            }
            else
            {
                StoredScoreEntryView &entry = bank.entries[difficulty][row];
                ascii->QueueTextFormat(&position, g_PauseScoreUndatedFormat, ++row,
                    entry.name, static_cast<long>(entry.score), entry.rank);
            }
            position.y = static_cast<float>(position.y + 18.0);
        }
        ascii = g_AsciiScene;
        ascii->selectedIndex = -1;
        break;
    }
    }
    TextStyle(ascii) = 0;
    return 1;
}
