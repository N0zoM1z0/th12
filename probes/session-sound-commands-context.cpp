// Actual sound queue service with independent inputs; never executed.
#include "SoundQueue.hpp"
int __cdecl QueueSessionDummyMusic();
extern "C" int __stdcall SoundQueueProbe(int kind, SoundManagerQueueView *manager,
    MusicControllerView *music, int opcode, int value, const char *text, void *context);
extern "C" int __stdcall SessionSoundCommandsProbe(int kind, SoundManagerQueueView *manager,
    MusicControllerView *music, int opcode, int value, const char *text, void *context)
{
    if (kind == 9) return QueueSessionDummyMusic();
    return SoundQueueProbe(kind, manager, music, opcode, value, text, context);
}
