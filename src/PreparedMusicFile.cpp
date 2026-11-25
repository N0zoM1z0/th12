#include "SoundQueue.hpp"
#include "MusicStream.hpp"

extern int __stdcall FindSoundTrack(const char *name, SoundManagerQueueView *self);
extern void __cdecl TraceSoundQueue(const char *format, ...);
extern const char g_PreparedMusicFileTrace[];

namespace
{
__forceinline MusicControllerView *&PreparedController(SoundManagerQueueView *self)
{
    return self->musicController;
}
}

int __stdcall StartPreparedMusicFile(const char *filename)
{
    SoundManagerQueueView *self = &g_SoundManagerQueue;
    if (!PreparedController(self)) return -1;
    int index = FindSoundTrack(filename, self);
    MusicControllerView *controller = PreparedController(self);
    ConfigureMusicDecoder(controller->decoder, self->records + index, 0);
    TraceSoundQueue(g_PreparedMusicFileTrace, index);
    return 0;
}
