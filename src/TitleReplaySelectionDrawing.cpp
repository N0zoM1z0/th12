#include "TitleSceneLifetime.hpp"
#include "ReplaySessionLifetime.hpp"
#include "AsciiTextQueue.hpp"
#include <time.h>
#include <string.h>

extern const char *g_TitleReplayFormats[];
extern const char *const g_TitleReplayPlayerNames[], *const g_TitleReplayDifficultyNames[];
extern const char *const g_TitleReplayStageNames[], *const g_TitleStageNames[];
extern const char g_TitleStageUnavailableFormat[], g_TitleReplayStageValueFormat[];
extern char g_TitleReplayUserName[5];

namespace
{
// The file metadata packs its eight-byte timestamp at offset 0Ch.
#pragma pack(push, 4)
struct TitleReplayMetadata
{
    char name[12];
    __time64_t timestamp;
    unsigned int value014;
    unsigned char unknown018[0x54 - 0x18];
    float metric054;
    unsigned int unknown058;
    int primarySelection, secondarySelection, difficulty, stage;
    unsigned int value06c;
};
#pragma pack(pop)
struct TitleReplaySceneFields
{
    unsigned char unknown000[0x24];
    int phase;
    unsigned char unknown028[0x5a78 - 0x28];
    int selectedReplay;
};
struct TitleReplayStageValues
{
    unsigned char unknown000[0x0c];
    unsigned int value00c;
    unsigned char unknown010[0x38 - 0x10];
    unsigned int value038;
};
struct TitleReplayAsciiStyle
{
    unsigned char unknown000[0x18f94];
    unsigned int value18f94;
};
typedef char TitleReplayDrawingLayout[(
    sizeof(__time64_t) == 8 &&
    offsetof(TitleReplayMetadata, timestamp) == 0x0c &&
    offsetof(TitleReplayMetadata, metric054) == 0x54 &&
    offsetof(TitleReplayMetadata, primarySelection) == 0x5c &&
    offsetof(TitleReplayMetadata, value06c) == 0x6c &&
    offsetof(TitleReplaySceneFields, selectedReplay) == 0x5a78 &&
    offsetof(TitleReplayStageValues, value038) == 0x38 &&
    offsetof(TitleReplayAsciiStyle, value18f94) == 0x18f94) ? 1 : -1];
inline TitleReplayAsciiStyle &Style(AsciiSceneView *ascii)
{ return *reinterpret_cast<TitleReplayAsciiStyle *>(ascii); }
inline void CopyUserReplayName(ReplaySessionView *replay)
{
    memcpy(g_TitleReplayUserName, reinterpret_cast<const char *>(replay) + 0x1e7, 4);
    g_TitleReplayUserName[4] = 0;
}
}

int __stdcall DrawTitleState11(TitleSceneView *scene)
{
    TitleReplaySceneFields *state = reinterpret_cast<TitleReplaySceneFields *>(scene);
    switch (state->phase)
    {
    case 4:
    {
        CameraVector position = {58.0f, 80.0f, 0.0f};
        int selected = state->selectedReplay;
        TitleReplayMetadata *metadata =
            static_cast<TitleReplayMetadata *>(scene->replays[selected]->payload);
        if (scene->time.current < 10)
            position.y = static_cast<float>((10.0 - scene->time.fraction) *
                ((selected % 25) * 15) / 10.0 + 80.0);
        Style(g_AsciiScene).value18f94 = 1;
        tm *date = _localtime64(&metadata->timestamp);
        if (scene->selection1d8.position.current == 0)
            g_AsciiScene->QueueTextFormat(&position, g_TitleReplayFormats[0],
                state->selectedReplay + 1, metadata->name, date->tm_year % 100,
                date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min,
                g_TitleReplayPlayerNames[metadata->secondarySelection + 2 * metadata->primarySelection],
                g_TitleReplayDifficultyNames[metadata->difficulty],
                g_TitleReplayStageNames[metadata->stage], metadata->metric054);
        else
        {
            CopyUserReplayName(scene->replays[state->selectedReplay]);
            g_AsciiScene->QueueTextFormat(&position, g_TitleReplayFormats[2],
                g_TitleReplayUserName, metadata->name, date->tm_year % 100,
                date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min,
                g_TitleReplayPlayerNames[metadata->secondarySelection + 2 * metadata->primarySelection],
                g_TitleReplayDifficultyNames[metadata->difficulty],
                g_TitleReplayStageNames[metadata->stage], metadata->metric054);
        }
        if (scene->time.current >= 10)
        {
            position.x = 220.0f;
            position.y = 128.0f;
            for (int stage = 1; stage < 8; ++stage)
            {
                AsciiSceneView *ascii = g_AsciiScene;
                ascii->selectedIndex = scene->selection.position.current == stage - 1 ?
                    static_cast<int>(0xffffff00u) : static_cast<int>(0xff808080u);
                ReplaySessionView *replay = scene->replays[state->selectedReplay];
                if (!replay->cursors[stage].unknown010)
                    ascii->QueueTextFormat(&position, g_TitleStageUnavailableFormat, g_TitleStageNames[stage]);
                else
                {
                    unsigned int first, second;
                    TitleReplayStageValues *next;
                    if (stage < 6 && (next = reinterpret_cast<TitleReplayStageValues *>(
                            replay->cursors[stage + 1].unknown010)) != 0)
                    {
                        first = next->value00c;
                        second = next->value038;
                    }
                    else
                    {
                        first = metadata->value014;
                        second = metadata->value06c;
                    }
                    ascii->QueueTextFormat(&position, g_TitleReplayStageValueFormat,
                        g_TitleStageNames[stage], first, second);
                }
                position.y = static_cast<float>(position.y + 18.0);
            }
        }
        AsciiSceneView *ascii = g_AsciiScene;
        ascii->selectedIndex = -1;
        Style(ascii).value18f94 = 0;
        return 1;
    }
    case 2:
    {
        AsciiSceneView *ascii = g_AsciiScene;
        Style(ascii).value18f94 = 1;
        CameraVector position = {58.0f, 80.0f, 0.0f};
        for (int index = scene->selection1d8.position.current * 25;
             index < (scene->selection1d8.position.current + 1) * 25; ++index)
        {
            ascii->selectedIndex = scene->selection.position.current == index % 25 ?
                static_cast<int>(0xffffff00u) : static_cast<int>(0xff808080u);
            ReplaySessionView **slot = &scene->replays[index];
            if (*slot)
            {
                TitleReplayMetadata *metadata = static_cast<TitleReplayMetadata *>((*slot)->payload);
                tm *date = _localtime64(&metadata->timestamp);
                if (scene->selection1d8.position.current == 0)
                    g_AsciiScene->QueueTextFormat(&position, g_TitleReplayFormats[0],
                        index + 1, metadata->name, date->tm_year % 100,
                        date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min,
                        g_TitleReplayPlayerNames[metadata->secondarySelection + 2 * metadata->primarySelection],
                        g_TitleReplayDifficultyNames[metadata->difficulty],
                        g_TitleReplayStageNames[metadata->stage], metadata->metric054);
                else
                {
                    CopyUserReplayName(*slot);
                    g_AsciiScene->QueueTextFormat(&position, g_TitleReplayFormats[2],
                        g_TitleReplayUserName, metadata->name, date->tm_year % 100,
                        date->tm_mon + 1, date->tm_mday, date->tm_hour, date->tm_min,
                        g_TitleReplayPlayerNames[metadata->secondarySelection + 2 * metadata->primarySelection],
                        g_TitleReplayDifficultyNames[metadata->difficulty],
                        g_TitleReplayStageNames[metadata->stage], metadata->metric054);
                }
            }
            else
                ascii->QueueTextFormat(&position,
                    g_TitleReplayFormats[scene->selection1d8.position.current != 0 ? 3 : 1], index + 1);
            position.y = static_cast<float>(position.y + 15.0);
            ascii = g_AsciiScene;
        }
        ascii->selectedIndex = -1;
        Style(ascii).value18f94 = 0;
        break;
    }
    }
    return 1;
}
