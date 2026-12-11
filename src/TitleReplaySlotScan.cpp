#include "TitleReplaySlotScan.hpp"
#include "TitleSceneLifetime.hpp"
#include "ReplayPauseStates.hpp"
#include "ReplayMenuSlotSave.hpp"
#include <direct.h>
#include <stdio.h>

extern const char g_TitleReplayUserPattern[], g_TitleReplayParentDirectory[];

namespace
{
struct TitleReplayScanFields
{
    unsigned char unknown000[0x5c18];
    unsigned int flags;
};
typedef char TitleReplayScanFlagsOffset[(offsetof(TitleReplayScanFields, flags) ==
    offsetof(TitleSceneView, unknown5c14) + 4) ? 1 : -1];
}

void __cdecl ScanTitleReplaySlots()
{
    TitleSceneView *scene = g_TitleScene;
    unsigned int &flags = reinterpret_cast<TitleReplayScanFields *>(scene)->flags;
    char filename[64];
    for (int index = 1; index <= 25; ++index)
    {
        sprintf(filename, g_ReplayMenuSlotFilename, index);
        scene->replays[index - 1] = LoadReplayMenuSlot(filename);
        if (flags & 4) break;
    }
    _mkdir(g_ReplaySaveDirectory);
    _chdir(g_ReplaySaveDirectory);
    WIN32_FIND_DATAA data;
    HANDLE search = FindFirstFileA(g_TitleReplayUserPattern, &data);
    if (search != INVALID_HANDLE_VALUE)
    {
        for (int index = 25; index < 75; ++index)
        {
            _chdir(g_TitleReplayParentDirectory);
            scene->replays[index] = LoadReplayMenuSlot(data.cFileName);
            _chdir(g_ReplaySaveDirectory);
            if ((flags & 4) || !FindNextFileA(search, &data)) break;
        }
    }
    // The native owner also attempts to close an invalid search handle.
    FindClose(search);
    _chdir(g_TitleReplayParentDirectory);
    flags = (flags & ~4u) | 8;
}
