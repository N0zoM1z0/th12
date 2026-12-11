#include "TitleReplaySlotScan.hpp"
#include "TitleSceneLifetime.hpp"
#include "ReplayPauseStates.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

TitleSceneView *g_TitleScene;
extern const char g_ReplayMenuSlotFilename[] = "th12_%.2d.rpy";
extern const char g_ReplaySaveDirectory[] = "replay";
extern const char g_TitleReplayUserPattern[] = "th12_ud????.rpy";
extern const char g_TitleReplayParentDirectory[] = "../";

namespace
{
char fixtureRoot[MAX_PATH];
char names[100][MAX_PATH];
unsigned int markers[100];
int callCount, cancelAfter;
unsigned int &Flags()
{
    return *reinterpret_cast<unsigned int *>(g_TitleScene->unknown5c14 + 4);
}
ReplaySessionView *Marker(int index)
{
    return reinterpret_cast<ReplaySessionView *>(&markers[index]);
}
void AssertRoot()
{
    char cwd[MAX_PATH];
    assert(GetCurrentDirectoryA(MAX_PATH, cwd));
    assert(_stricmp(cwd, fixtureRoot) == 0);
}
void ResetScan(int cancel)
{
    callCount = 0;
    cancelAfter = cancel;
    memset(g_TitleScene->replays, 0, sizeof(g_TitleScene->replays));
    Flags() = 0x20;
}
void AssertFixedSlots()
{
    for (int i = 0; i < 25; ++i)
    {
        char expected[64];
        sprintf(expected, g_ReplayMenuSlotFilename, i + 1);
        assert(strcmp(expected, names[i]) == 0);
        assert(g_TitleScene->replays[i] == Marker(i));
    }
}
void CreateReplayFile(int index)
{
    char path[MAX_PATH];
    sprintf(path, "replay\\th12_ud%04d.rpy", index);
    HANDLE file = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_NEW,
        FILE_ATTRIBUTE_NORMAL, 0);
    assert(file != INVALID_HANDLE_VALUE);
    assert(CloseHandle(file));
}
void DeleteReplayFile(int index)
{
    char path[MAX_PATH];
    sprintf(path, "replay\\th12_ud%04d.rpy", index);
    assert(DeleteFileA(path));
}
}

// Test-only loader boundary: track filenames, cancellation and slot publication.
// The exact-comparison recipe links the maintained real loader instead.
ReplaySessionView *__stdcall LoadReplayMenuSlot(const char *filename)
{
    AssertRoot();
    assert(callCount < 100 && strlen(filename) < MAX_PATH);
    int index = callCount++;
    strcpy(names[index], filename);
    if (callCount == cancelAfter) Flags() |= 4;
    return Marker(index);
}

int main()
{
    char initial[MAX_PATH], temp[MAX_PATH];
    assert(GetCurrentDirectoryA(MAX_PATH, initial));
    assert(GetTempPathA(MAX_PATH, temp));
    assert(GetTempFileNameA(temp, "tht", 0, fixtureRoot));
    assert(DeleteFileA(fixtureRoot));
    assert(CreateDirectoryA(fixtureRoot, 0));
    assert(SetCurrentDirectoryA(fixtureRoot));
    // This fixture exercises only the reviewed plain-data fields, not lifetime.
    g_TitleScene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    assert(g_TitleScene);

    ResetScan(0);
    ScanTitleReplaySlots();
    AssertRoot();
    assert(callCount == 25 && Flags() == 0x28);
    AssertFixedSlots();
    assert(g_TitleScene->replays[25] == 0);

    CreateReplayFile(1);
    ResetScan(0);
    ScanTitleReplaySlots();
    AssertRoot();
    assert(callCount == 26 && Flags() == 0x28);
    AssertFixedSlots();
    assert(strcmp(names[25], "th12_ud0001.rpy") == 0);
    assert(g_TitleScene->replays[25] == Marker(25));
    assert(g_TitleScene->replays[26] == 0);

    // The native flow still enters the user scan after fixed-slot cancellation.
    ResetScan(1);
    ScanTitleReplaySlots();
    AssertRoot();
    assert(callCount == 2 && Flags() == 0x28);
    assert(g_TitleScene->replays[0] == Marker(0));
    assert(g_TitleScene->replays[1] == 0);
    assert(g_TitleScene->replays[25] == Marker(1));
    assert(strcmp(names[1], "th12_ud0001.rpy") == 0);

    // Do not assume enumeration order; only check the native 50-user-slot cap.
    for (int i = 2; i <= 52; ++i) CreateReplayFile(i);
    ResetScan(0);
    ScanTitleReplaySlots();
    AssertRoot();
    assert(callCount == 75 && Flags() == 0x28);
    AssertFixedSlots();
    for (int i = 25; i < 75; ++i)
    {
        assert(strncmp(names[i], "th12_ud", 7) == 0);
        assert(g_TitleScene->replays[i] == Marker(i));
    }
    assert(g_TitleScene->replays[75] == 0);

    for (int i = 1; i <= 52; ++i) DeleteReplayFile(i);
    assert(RemoveDirectoryA("replay"));
    free(g_TitleScene);
    g_TitleScene = 0;
    assert(SetCurrentDirectoryA(initial));
    assert(RemoveDirectoryA(fixtureRoot));
    return 0;
}
