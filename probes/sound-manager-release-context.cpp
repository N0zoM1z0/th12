#include "SoundQueue.hpp"

int __cdecl ReleaseSoundManager();
extern "C" int __stdcall SoundDispatchProbe(int, SoundManagerQueueView *, const char *);

// Independent dispatch inputs retain the real music-close provider context.
// This linked anchor harness is never a runnable game.
extern "C" int __stdcall SoundManagerReleaseProbe(int operation,
    SoundManagerQueueView *manager, const char *name)
{
    if (operation == 3)
        return ReleaseSoundManager();
    return SoundDispatchProbe(operation, manager, name);
}
