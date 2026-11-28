// Actual sound queue service with independent inputs; never executed.
#include "SoundQueue.hpp"
int __cdecl QueueSessionDummyMusic();
int __stdcall PlaySessionMusic(int track, int index);
extern "C" int __stdcall SoundQueueProbe(int kind, SoundManagerQueueView *manager,
    MusicControllerView *music, int opcode, int value, const char *text, void *context);
extern "C" int __stdcall SessionSoundCommandsProbe(int kind, SoundManagerQueueView *manager,
    MusicControllerView *music, int opcode, int value, const char *text, void *context)
{
    if (kind == 9) return QueueSessionDummyMusic();
    if (kind == 10) return PlaySessionMusic(opcode, value);
    return SoundQueueProbe(kind, manager, music, opcode, value, text, context);
}
