#include "SoundQueue.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"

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
