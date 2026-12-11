#include "SessionMusicFade.hpp"
#include "SoundQueue.hpp"

extern "C" int __stdcall SessionMusicFadeProbe(int operation, float seconds,
    SoundManagerQueueView *manager, int opcode, int value, const char *text)
{
    if (operation == 0) return QueueSessionMusicFade(seconds);
    EnqueueSoundCommand(manager, opcode, value, text);
    return 0;
}
