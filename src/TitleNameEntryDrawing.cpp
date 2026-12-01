#include "TitleSceneLifetime.hpp"
#include "AsciiTextQueue.hpp"
#include "ReplaySessionLifetime.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <time.h>

extern const char *const g_TitleStageNames[];
extern const char *const g_TitleReplayPlayerNames[], *const g_TitleReplayDifficultyNames[];
extern const char *const g_TitleReplayStageNames[];
extern const char g_TitleScoreDatedFormat[], g_TitleScoreUndatedFormat[];
extern const char g_TitleNameCharacters[], g_TitleNameTextFormat[];
extern const char g_TitleNameCursorFormat[], g_TitleNameCharacterFormat[];
extern const char g_TitleReplaySlotFormat[], g_TitleReplayEmptySlotFormat[];
extern const char g_TitleReplayPendingName[];

namespace
{
#pragma pack(push, 4)
struct NameEntryScore
{
    unsigned int score;
    signed char stage, rank;
    char name[10];
    __time64_t timestamp;
    float metric;
};
struct NameEntryReplayMetadata
{
    char name[12];
    __time64_t timestamp;
    unsigned char unknown014[0x54 - 0x14];
    float metric;
    unsigned int unknown058;
    int primarySelection, secondarySelection, difficulty, stage;
};
#pragma pack(pop)
struct NameEntryScoreRecord
{
    unsigned char unknown000[0x18];
    NameEntryScore entries[5][10];
    unsigned char unknown590[0x45f4 - 0x590];
};
struct NameEntrySettings
{
    unsigned char unknown000[0x50];
    int primarySelection, secondarySelection;
    unsigned char unknown058[0x10];
    int difficulty;
};
struct NameEntryFields
{
    unsigned char unknown000[0x24];
    int phase;
    unsigned char unknown028[0x5978 - 0x28];
    char name[12];
    int cursor, committed;
    unsigned char unknown598c[0x5a78 - 0x598c];
    int selectedReplay;
};
struct NameEntryAsciiStyle
{
    unsigned char unknown000[0x18f94];
    unsigned int value;
};
typedef char NameEntryDrawingLayout[(
    sizeof(__time64_t) == 8 && sizeof(NameEntryScore) == 0x1c &&
    offsetof(NameEntryScore, timestamp) == 0x10 &&
    offsetof(NameEntryScore, metric) == 0x18 &&
    sizeof(NameEntryScoreRecord) == 0x45f4 &&
    offsetof(NameEntryScoreRecord, entries) == 0x18 &&
    offsetof(NameEntryReplayMetadata, timestamp) == 0x0c &&
    offsetof(NameEntryReplayMetadata, metric) == 0x54 &&
    offsetof(NameEntryReplayMetadata, primarySelection) == 0x5c &&
    offsetof(NameEntryReplayMetadata, stage) == 0x68 &&
    offsetof(NameEntrySettings, primarySelection) == 0x50 &&
    offsetof(NameEntrySettings, secondarySelection) == 0x54 &&
    offsetof(NameEntrySettings, difficulty) == 0x68 &&
    offsetof(NameEntryFields, phase) == 0x24 &&
    offsetof(NameEntryFields, name) == 0x5978 &&
    offsetof(NameEntryFields, cursor) == 0x5984 &&
    offsetof(NameEntryFields, committed) == 0x5988 &&
    offsetof(NameEntryFields, selectedReplay) == 0x5a78 &&
    offsetof(NameEntryAsciiStyle, value) == 0x18f94) ? 1 : -1];

inline NameEntrySettings &Settings()
{ return *reinterpret_cast<NameEntrySettings *>(&g_SessionSettings); }
inline NameEntryAsciiStyle &NameStyle(AsciiSceneView *ascii)
{ return *reinterpret_cast<NameEntryAsciiStyle *>(ascii); }
inline NameEntryScore *CurrentScore(int difficulty, int row)
{
    NameEntryScoreRecord *records =
        reinterpret_cast<NameEntryScoreRecord *>(g_ReplayRecordingWorkspace);
    return &records[Settings().primarySelection * 2 + Settings().secondarySelection]
        .entries[difficulty][row];
}

}

int __stdcall DrawTitleState14(TitleSceneView *scene)
{
    NameEntryFields *state = reinterpret_cast<NameEntryFields *>(scene);
    switch (state->phase)
    {
    case 2:
    {
        CameraVector position = {48.0f, 160.0f, 0.0f};
        int difficulty = Settings().difficulty;
        AsciiSceneView *ascii = g_AsciiScene;
        NameStyle(ascii).value = 1;
        int row = 0;
        for (int shade = 255; shade > 95; shade -= 16)
        {
            ascii = g_AsciiScene;
            if (state->committed)
                ascii->selectedIndex = static_cast<int>(0xff0000ffu |
                    (shade << 16) | (shade << 8));
            else
                ascii->selectedIndex = scene->selection.position.current == row ?
                    -1 : static_cast<int>(0xff404040u);
            NameEntryScore *entry = CurrentScore(difficulty, row);
            if (entry->timestamp != 0)
            {
                tm *date = _localtime64(&entry->timestamp);
                entry = CurrentScore(difficulty, row);
                ascii = g_AsciiScene;
                ascii->QueueTextFormat(&position, g_TitleScoreDatedFormat,
                    ++row, entry->name, entry->score, entry->rank,
                    date->tm_year + 1900, date->tm_mon + 1, date->tm_mday,
                    date->tm_hour, date->tm_min, g_TitleStageNames[entry->stage], entry->metric);
            }
            else
                ascii->QueueTextFormat(&position, g_TitleScoreUndatedFormat,
                    ++row, entry->name, entry->score, entry->rank, entry->metric);
            position.y = static_cast<float>(position.y + 18.0);
        }
        if (state->committed == 0)
        {
            ascii = g_AsciiScene;
            position.x = 84.0f;
            position.y = static_cast<float>(scene->selection.position.current * 18.0 + 160.0);
            position.z = 0.0f;
            ascii->selectedIndex = -1;
            ascii->QueueTextFormat(&position, g_TitleNameTextFormat, state->name);
            position.x = static_cast<float>(state->cursor * 9 + 84.0);
            if (state->cursor == 8) position.x = static_cast<float>(position.x - 9.0);
            ascii = g_AsciiScene;
            ascii->selectedIndex = static_cast<int>(0xffffff00u);
            ascii->QueueTextFormat(&position, g_TitleNameCursorFormat);
            position.x = 212.0f;
            position.y = 360.0f;
            position.z = 0.0f;
            ascii = g_AsciiScene;
            ascii->selectedIndex = -1;
            for (int key = 0; key < 91; ++key)
            {
                ascii = g_AsciiScene;
                ascii->selectedIndex = scene->selection5990.position.current == key ?
                    static_cast<int>(0xffffff00u) : static_cast<int>(0xff808080u);
                if (key < 88)
                    ascii->QueueTextFormat(&position, g_TitleNameCharacterFormat, g_TitleNameCharacters[key]);
                else
                    ascii->QueueTextFormat(&position, g_TitleNameCharacterFormat,
                        key == 88 ? 0x81 : key == 89 ? 0x7f : 0x80);
                if (key % 13 == 12)
                {
                    position.x = 212.0f;
                    position.y = static_cast<float>(position.y + 16.0);
                }
                else position.x = static_cast<float>(position.x + 18.0);
            }
            g_AsciiScene->selectedIndex = -1;
        }
        break;
    }
    }
    return 1;
}

int __stdcall DrawTitleState15(TitleSceneView *scene)
{
    NameEntryFields *state = reinterpret_cast<NameEntryFields *>(scene);
    AsciiSceneView *resetAscii;
    switch (state->phase)
    {
    case 3:
    {
        CameraVector headerPosition = {58.0f, 240.0f, 0.0f};
        int selected = state->selectedReplay;
        if (scene->time.current < 10)
            headerPosition.y = static_cast<float>((10.0 - scene->time.fraction) *
                ((selected * 15 + 80) - 240.0) / 10.0 + 240.0);
        NameEntryReplayMetadata *metadata =
            static_cast<NameEntryReplayMetadata *>(g_ReplaySession->payload);
        tm *date = _localtime64(&metadata->timestamp);
        g_AsciiScene->QueueTextFormat(&headerPosition, g_TitleReplaySlotFormat,
            selected + 1, g_TitleReplayPendingName, date->tm_year % 100,
            date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min,
            g_TitleReplayPlayerNames[metadata->secondarySelection + 2 * metadata->primarySelection],
            g_TitleReplayDifficultyNames[metadata->difficulty], g_TitleReplayStageNames[8], metadata->metric);
        if (scene->time.current >= 10)
        {
            CameraVector position = {112.0f, 240.0f, 0.0f};
            AsciiSceneView *ascii = g_AsciiScene;
            ascii->selectedIndex = -1;
            ascii->QueueTextFormat(&position, g_TitleNameTextFormat, state->name);
            position.x = static_cast<float>(state->cursor * 9 + 112.0);
            if (state->cursor == 8) position.x = static_cast<float>(position.x - 9.0);
            ascii = g_AsciiScene;
            ascii->selectedIndex = static_cast<int>(0xffffff00u);
            ascii->QueueTextFormat(&position, g_TitleNameCursorFormat);
            position.x = 212.0f;
            position.y = 360.0f;
            position.z = 0.0f;
            ascii = g_AsciiScene;
            ascii->selectedIndex = -1;
            for (int key = 0; key < 91; ++key)
            {
                ascii = g_AsciiScene;
                ascii->selectedIndex = scene->selection5990.position.current == key ?
                    static_cast<int>(0xffffff00u) : static_cast<int>(0xff808080u);
                if (key < 88)
                    ascii->QueueTextFormat(&position, g_TitleNameCharacterFormat, g_TitleNameCharacters[key]);
                else
                    ascii->QueueTextFormat(&position, g_TitleNameCharacterFormat,
                        key == 88 ? 0x81 : key == 89 ? 0x7f : 0x80);
                if (key % 13 == 12)
                {
                    position.x = 212.0f;
                    position.y = static_cast<float>(position.y + 16.0);
                }
                else position.x = static_cast<float>(position.x + 18.0);
            }
            resetAscii = g_AsciiScene;
            resetAscii->selectedIndex = -1;
        }
        else resetAscii = g_AsciiScene;
        break;
    }
    case 2:
    {
        CameraVector position = {58.0f, 80.0f, 0.0f};
        AsciiSceneView *ascii = g_AsciiScene;
        NameStyle(ascii).value = 1;
        for (int row = 0; row < 25; ++row)
        {
            ascii = g_AsciiScene;
            ascii->selectedIndex = scene->selection.position.current == row ?
                static_cast<int>(0xffffff00u) : static_cast<int>(0xff808080u);
            ReplaySessionView *replay = scene->replays[row];
            if (replay)
            {
                NameEntryReplayMetadata *metadata = static_cast<NameEntryReplayMetadata *>(replay->payload);
                tm *date = _localtime64(&metadata->timestamp);
                ascii = g_AsciiScene;
                ascii->QueueTextFormat(&position, g_TitleReplaySlotFormat,
                    row + 1, metadata->name, date->tm_year % 100,
                    date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min,
                    g_TitleReplayPlayerNames[metadata->secondarySelection + 2 * metadata->primarySelection],
                    g_TitleReplayDifficultyNames[metadata->difficulty],
                    g_TitleReplayStageNames[metadata->stage], metadata->metric);
            }
            else ascii->QueueTextFormat(&position, g_TitleReplayEmptySlotFormat, row + 1);
            position.y = static_cast<float>(position.y + 15.0);
        }
        resetAscii = g_AsciiScene;
        break;
    }
    default:
        return 1;
    }
    NameStyle(resetAscii).value = 0;
    resetAscii->selectedIndex = -1;
    return 1;
}
