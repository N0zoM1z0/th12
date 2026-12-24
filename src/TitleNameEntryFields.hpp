#pragma once
#include "TitleNameEntry.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SessionHostState.hpp"
#include "SoundEffectEnqueue.hpp"

struct TitleNameEntryFields
{
    unsigned char unknown000[0x5978];
    char name[12];
    int cursor, committed;
    unsigned char unknown598c[0x5a78 - 0x598c];
    int selectedReplay;
};
typedef char TitleNameEntryLayout[(offsetof(TitleNameEntryFields, name) == 0x5978 &&
    offsetof(TitleNameEntryFields, cursor) == 0x5984 &&
    offsetof(TitleNameEntryFields, committed) == 0x5988 &&
    offsetof(TitleNameEntryFields, selectedReplay) == 0x5a78 &&
    offsetof(ScoreRecordingWorkspaceView, metadata) +
        offsetof(StoredScoreMetadataView, name) == 0x1e9c0) ? 1 : -1];

namespace
{
__forceinline char *LastTitleName()
{
    return static_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace)->metadata.name;
}
// The animation services take the stored word by reference as an id.
__forceinline const AnimationVmId &VmId(const unsigned int &value)
{
    return reinterpret_cast<const AnimationVmId &>(value);
}
__forceinline unsigned int &TitleNameSlot(TitleSceneView *scene, int script)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[script];
}
__forceinline int ClampTitleNameRow(int value, int count)
{
    if (value >= count) return count - 1;
    const int nonnegativeMask = value < 0 ? 0 : -1;
    return value & nonnegativeMask;
}
__forceinline void SelectTitleNameRow(MenuSelectionView &selection, int value)
{
    const int count = selection.position.count;
    if (count) selection.position.current = ClampTitleNameRow(value, count);
    else selection.position.current = value;
}
__forceinline bool TitleNameInput(unsigned int buttons)
{
    return (g_InputState.pressed & buttons) || (g_InputState.repeat & buttons);
}
__forceinline void InitializeTitleNameGrid(TitleSceneView *scene)
{
    SelectTitleNameRow(scene->selection5990, 0);
    scene->selection5990.position.count = 91;
    scene->selection5990.wrapEnabled = 1;
}
// Restores the last entered name and leaves the cursor after its last
// non-space character.
__forceinline void RestoreTitleName(TitleNameEntryFields *fields, MenuSelectionView &grid)
{
    strcpy(fields->name, LastTitleName());
    fields->cursor = 0;
    if (strcmp(fields->name, g_TitleReplayPendingName))
        MoveMenuSelection(&grid, -1);
    int length = 8;
    while (length > 0 && fields->name[length - 1] == ' ') --length;
    fields->cursor = length;
}
__forceinline void MoveTitleNameGrid(MenuSelectionView &grid)
{
    grid.position.previous = grid.position.current;
    if (TitleNameInput(0x10))
        MoveMenuSelection(&grid, -13);
    if (TitleNameInput(0x20))
        MoveMenuSelection(&grid, 13);
    if (TitleNameInput(0x40))
    {
        const int current = grid.position.current;
        if (current % 13 != 0) MoveMenuSelection(&grid, -1);
        else MoveMenuSelection(&grid, 12);
    }
    if (TitleNameInput(0x80))
    {
        const int current = grid.position.current;
        if (current % 13 != 12) MoveMenuSelection(&grid, 1);
        else MoveMenuSelection(&grid, -12);
    }
    if (grid.position.previous != grid.position.current)
        QueueMenuSound(0, 10);
}
}
