#include "SoundQueue.hpp"

int __stdcall FindSoundTrack(const char *name, SoundManagerQueueView *self);
void __stdcall ClosePreparedMusic(SoundManagerQueueView *self);

extern "C" int __stdcall SoundDispatchProbe(int kind, SoundManagerQueueView *manager,
    const char *name)
{
    switch (kind)
    {
    case 0: return ProcessSoundQueue();
    case 1: return FindSoundTrack(name, manager);
    case 2: ClosePreparedMusic(manager); break;
    }
    return 0;
}
