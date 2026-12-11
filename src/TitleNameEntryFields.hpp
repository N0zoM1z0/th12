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
__forceinline unsigned int &TitleNameSlot(TitleSceneView *scene, int script)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[script];
}
__forceinline void SelectTitleNameRow(MenuSelectionView &selection, int value)
{
    int count = selection.position.count;
    if (count && value >= count) value = count - 1;
    selection.position.current = value;
}
__forceinline void InitializeTitleNameGrid(MenuSelectionView &grid)
{
    SelectTitleNameRow(grid, 0);
    grid.position.count = 91;
    grid.wrapEnabled = 1;
}
__forceinline int RestoreTitleName(TitleNameEntryFields *fields, MenuSelectionView &grid)
{
    strcpy(fields->name, LastTitleName());
    if (strcmp(fields->name, g_TitleReplayPendingName))
        MoveMenuSelection(&grid, -1);
    int length = 8;
    while (length > 0 && fields->name[length - 1] == ' ') --length;
    return length;
}
__forceinline void MoveTitleNameGrid(MenuSelectionView &grid)
{
    grid.position.previous = grid.position.current;
    if ((g_InputState.pressed & 0x10) || (g_InputState.repeat & 0x10))
        MoveMenuSelection(&grid, -13);
    if ((g_InputState.pressed & 0x20) || (g_InputState.repeat & 0x20))
        MoveMenuSelection(&grid, 13);
    if ((g_InputState.pressed & 0x40) || (g_InputState.repeat & 0x40))
        MoveMenuSelection(&grid, grid.position.current % 13 == 0 ? 12 : -1);
    if ((g_InputState.pressed & 0x80) || (g_InputState.repeat & 0x80))
        MoveMenuSelection(&grid, grid.position.current % 13 == 12 ? -12 : 1);
    if (grid.position.current != grid.position.previous)
        QueueMenuSound(0, 10);
}
__forceinline void AppendTitleNameCharacter(TitleNameEntryFields *fields,
    MenuSelectionView &grid, char value)
{
    if (fields->cursor < 8)
    {
        fields->name[fields->cursor] = value;
        if (++fields->cursor >= 8)
            SelectMenuItem(90, &grid.position);
    }
    else
        fields->name[fields->cursor - 1] = value;
}
}
