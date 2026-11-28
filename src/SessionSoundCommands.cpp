#include "SoundQueue.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"
#include "GameplaySceneLifetime.hpp"

// Placeholder music command ("dummy") whose opcode follows runtime setting
// bit 10h; callers 00421CD0, 004227C0 and 0043F760.
int __cdecl QueueSessionDummyMusic()
{
    if (reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->settings & 0x10)
        EnqueueSoundCommand(&g_SoundManagerQueue, 4, 0, "dummy");
    else
        EnqueueSoundCommand(&g_SoundManagerQueue, 3, 0, "dummy");
    return 0;
}

struct StoredMusicFlagsView
{
    unsigned char unknown00000[0x1e9da];
    unsigned char heard[1];
};

// Stage/boss music request: optional reset command, the play command and the
// stored music-room flag. Callers include 00411420 and 004480C0.
int __stdcall PlaySessionMusic(int track, int index)
{
    if (reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->settings & 0x10)
        EnqueueSoundCommand(&g_SoundManagerQueue, 4, 0, "dummy");
    EnqueueSoundCommand(&g_SoundManagerQueue, 2, track, "dummy");
    reinterpret_cast<StoredMusicFlagsView *>(g_ReplayRecordingWorkspace)->heard[index] = 1;
    return 0;
}
