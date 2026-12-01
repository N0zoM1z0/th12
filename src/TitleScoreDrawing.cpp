#include "TitleSceneLifetime.hpp"
#include "AsciiTextQueue.hpp"
#include "GameplaySceneLifetime.hpp"
#include <time.h>

extern const char *const g_TitleStageNames[];
extern const char g_TitleScoreDatedFormat[], g_TitleScoreUndatedFormat[];
extern const char g_TitleScoreCountFormat[], g_TitleScoreTimeFormat[];

namespace
{
#pragma pack(push, 4)
struct TitleScoreEntry
{
    unsigned int score;
    signed char stage, rank;
    char name[10];
    __time64_t timestamp;
    float metric;
};
#pragma pack(pop)
struct TitleScoreRecord
{
    unsigned char unknown000[0x18];
    TitleScoreEntry entries[5][10];
    unsigned int count;
    int frames;
    unsigned int difficultyCounts[5];
    unsigned char unknown5ac[0x45f4 - 0x5ac];
};
struct TitleScoreSceneFields
{
    unsigned char unknown000[0x24];
    int phase;
};
struct TitleScoreAsciiStyle
{
    unsigned char unknown000[0x18f94];
    unsigned int value;
};
typedef char TitleScoreDrawingLayout[(
    sizeof(__time64_t) == 8 && sizeof(TitleScoreEntry) == 0x1c &&
    offsetof(TitleScoreEntry, name) == 6 &&
    offsetof(TitleScoreEntry, timestamp) == 0x10 &&
    offsetof(TitleScoreEntry, metric) == 0x18 &&
    sizeof(TitleScoreRecord) == 0x45f4 &&
    offsetof(TitleScoreRecord, entries) == 0x18 &&
    offsetof(TitleScoreRecord, count) == 0x590 &&
    offsetof(TitleScoreRecord, frames) == 0x594 &&
    offsetof(TitleScoreRecord, difficultyCounts) == 0x598 &&
    offsetof(TitleScoreSceneFields, phase) == 0x24 &&
    offsetof(TitleScoreAsciiStyle, value) == 0x18f94) ? 1 : -1];

inline TitleScoreRecord *Records()
{
    return reinterpret_cast<TitleScoreRecord *>(g_ReplayRecordingWorkspace);
}
inline TitleScoreAsciiStyle &Style(AsciiSceneView *ascii)
{
    return *reinterpret_cast<TitleScoreAsciiStyle *>(ascii);
}
}

int __stdcall DrawTitleState10(TitleSceneView *scene)
{
    switch (reinterpret_cast<TitleScoreSceneFields *>(scene)->phase)
    {
    case 2:
    {
        CameraVector position = {48.0f, 160.0f, 0.0f};
        int difficulty = scene->selection100.position.current;
        AsciiSceneView *ascii = g_AsciiScene;
        Style(ascii).value = 1;
        if (scene->selection1d8.position.current == 0)
        {
            for (int row = 0, shade = 255; row < 10; ++row, shade -= 16)
            {
                ascii->selectedIndex = static_cast<int>(0xff0000ffu |
                    (shade << 16) | (shade << 8));
                TitleScoreEntry *entry =
                    &Records()[scene->selection.position.current].entries[difficulty][row];
                if (entry->timestamp != 0)
                {
                    tm *date = _localtime64(&entry->timestamp);
                    entry = &Records()[scene->selection.position.current].entries[difficulty][row];
                    ascii = g_AsciiScene;
                    ascii->QueueTextFormat(&position, g_TitleScoreDatedFormat,
                        row + 1, entry->name, entry->score, entry->rank,
                        date->tm_year + 1900, date->tm_mon + 1, date->tm_mday,
                        date->tm_hour, date->tm_min, g_TitleStageNames[entry->stage], entry->metric);
                }
                else
                    ascii->QueueTextFormat(&position, g_TitleScoreUndatedFormat,
                        row + 1, entry->name, entry->score, entry->rank, entry->metric);
                position.y = static_cast<float>(position.y + 18.0);
                ascii = g_AsciiScene;
            }
        }
        position.x = 328.0f;
        position.y = 378.0f;
        ascii->selectedIndex = -1;
        ascii->QueueTextFormat(&position, g_TitleScoreCountFormat,
            Records()[scene->selection.position.current].count);
        position.y = 396.0f;
        int frames = Records()[scene->selection.position.current].frames;
        g_AsciiScene->QueueTextFormat(&position, g_TitleScoreTimeFormat,
            frames / 216000, frames / 3600 % 60, frames / 60 % 60);
        position.y = 414.0f;
        g_AsciiScene->QueueTextFormat(&position, g_TitleScoreCountFormat,
            Records()[scene->selection.position.current].difficultyCounts[difficulty]);
        ascii = g_AsciiScene;
        ascii->selectedIndex = -1;
        Style(ascii).value = 0;
        break;
    }
    }
    return 1;
}
