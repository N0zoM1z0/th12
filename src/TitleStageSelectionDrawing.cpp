#include "TitleSceneLifetime.hpp"
#include "AsciiTextQueue.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"

extern const char *const g_TitleStageNames[];
extern const char g_TitleStageUnavailableFormat[], g_TitleStageValueFormat[];

namespace
{
// Physical fields within the existing session-settings storage, not a new
// allocation or canonical declaration of the complete data owner.
struct TitleStageSettingsFields
{
    unsigned char unknown000[0x50];
    int primarySelection, secondarySelection;
    unsigned char unknown058[0x10];
    int difficulty;
};
struct TitleStageCell
{
    unsigned int value;
    unsigned char unknown004, available, unknown006[2];
};
struct TitleStageRecord
{
    unsigned char unknown000[0x5ac];
    TitleStageCell cells[4][6];
    unsigned char unknown66c[0x45f4 - 0x66c];
};
struct TitleStageSelectionFields
{
    unsigned char unknown000[0x24];
    int phase;
};
struct TitleAsciiStyleFields
{
    unsigned char unknown000[0x18f94];
    unsigned int value18f94;
};
typedef char TitleStageDrawingLayout[(
    offsetof(TitleStageSettingsFields, primarySelection) == 0x50 &&
    offsetof(TitleStageSettingsFields, secondarySelection) == 0x54 &&
    offsetof(TitleStageSettingsFields, difficulty) == 0x68 &&
    sizeof(TitleStageCell) == 8 && offsetof(TitleStageCell, available) == 5 &&
    sizeof(TitleStageRecord) == 0x45f4 &&
    offsetof(TitleStageRecord, cells) == 0x5ac &&
    offsetof(TitleStageSelectionFields, phase) == 0x24 &&
    offsetof(TitleAsciiStyleFields, value18f94) == 0x18f94) ? 1 : -1];

typedef TitleStageRecord TitleStageShotPair[2];

inline TitleStageCell &StageCell(TitleStageShotPair *records, int stage)
{
    TitleStageSettingsFields &settings =
        *reinterpret_cast<TitleStageSettingsFields *>(&g_SessionSettings);
    int secondarySelection = settings.secondarySelection;
    int primarySelection = settings.primarySelection;
    return records[primarySelection][secondarySelection]
        .cells[settings.difficulty][stage - 1];
}
inline TitleAsciiStyleFields &TextStyle(AsciiSceneView *ascii)
{
    return *reinterpret_cast<TitleAsciiStyleFields *>(ascii);
}
}

int __stdcall DrawTitleState8(TitleSceneView *scene)
{
    TitleStageSelectionFields *state = reinterpret_cast<TitleStageSelectionFields *>(scene);
    switch (state->phase)
    {
    case 2:
    case 3:
    {
        CameraVector position = {80.0f, 80.0f, 0.0f};
        AsciiSceneView *ascii = g_AsciiScene;
        TextStyle(ascii).value18f94 = 1;
        if (scene->time.current >= 10 || state->phase == 3)
        {
            position.x = 296.0f;
            position.y = 216.0f;
            for (int stage = 1; stage < 7; ++stage)
            {
                TitleStageShotPair *records = reinterpret_cast<TitleStageShotPair *>(g_ReplayRecordingWorkspace);
                if (scene->selection.position.current == stage - 1)
                {
                    if (StageCell(records, stage).available)
                    {
                        if (state->phase == 3 && scene->time.current % 4 >= 2)
                            ascii->selectedIndex = static_cast<int>(0xff000000u);
                        else
                            ascii->selectedIndex = static_cast<int>(0xffffff00u);
                    }
                    else ascii->selectedIndex = static_cast<int>(0xffdfdfdfu);
                }
                else ascii->selectedIndex = static_cast<int>(0xff808080u);
                if (!StageCell(records, stage).available)
                    ascii->QueueTextFormat(&position, g_TitleStageUnavailableFormat, g_TitleStageNames[stage]);
                else
                    ascii->QueueTextFormat(&position, g_TitleStageValueFormat, g_TitleStageNames[stage], StageCell(records, stage).value);
                position.y = static_cast<float>(position.y + 18.0);
                ascii = g_AsciiScene;
            }
        }
        ascii->selectedIndex = -1;
        TextStyle(ascii).value18f94 = 0;
        break;
    }
    }
    return 1;
}
