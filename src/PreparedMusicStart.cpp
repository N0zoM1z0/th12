#include "SoundQueue.hpp"
#include "MusicStream.hpp"
#include "MainRuntime.hpp"

extern int __stdcall StartPreparedMusicFile(const char *filename);
extern void __cdecl TraceSoundQueue(const char *format, ...);
extern const char g_PreparedMusicStartTrace[];
extern const GUID g_PreparedMusicStreamAlgorithm;

namespace
{
__forceinline unsigned char PreparedRuntimeByte(unsigned int offset)
{
    return reinterpret_cast<const unsigned char *>(&g_MainRuntime)[offset];
}
struct PreparedMusicCacheView
{
    unsigned char unknown000[0x1880];
    SoundTrackRecord *records[16];
    unsigned char *loaded[16];
    unsigned char *playback[16];
    DWORD bytes[16];
    int playing;
};
typedef char PreparedMusicCacheLayout[(
    offsetof(PreparedMusicCacheView, records) == 0x1880 &&
    offsetof(PreparedMusicCacheView, loaded) == 0x18c0 &&
    offsetof(PreparedMusicCacheView, playback) == 0x1900 &&
    offsetof(PreparedMusicCacheView, bytes) == 0x1940 &&
    offsetof(PreparedMusicCacheView, playing) == 0x1980) ? 1 : -1];
}

int __stdcall StartPreparedMusic(int index)
{
    SoundManagerQueueView *self = &g_SoundManagerQueue;
    PreparedMusicCacheView &cache = *reinterpret_cast<PreparedMusicCacheView *>(self);
    if (!self->enabled)
        return -1;
    if (!PreparedRuntimeByte(0x1e3))
        return -1;
    if (!reinterpret_cast<SoundDeviceOwnerView *>(self)->device)
        return -1;

    if (!(PreparedRuntimeByte(0x200) & 0x10))
        return StartPreparedMusicFile(self->filenames[index]);

    if (!cache.loaded[index])
        return -1;

    TraceSoundQueue(g_PreparedMusicStartTrace, index);
    SoundTrackRecord *record = cache.records[index];
    unsigned int blockAlign = record->blockAlign;
    unsigned int durationBytes = record->samplesPerSecond * blockAlign * 4U / 16U;
    g_SoundManagerQueue.musicEvent = CreateEventA(0, FALSE, FALSE, 0);
    self->thread = CreateThread(0, 0, MusicStreamingThread,
        *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x58),
        0, &self->threadId);
    durationBytes -= durationBytes % blockAlign;
    HRESULT result = reinterpret_cast<SoundDeviceOwnerView *>(self->enabled)->CreateMemoryMusicStream(&g_SoundManagerQueue.musicController,
        cache.playback[index], cache.bytes[index], cache.records[index],
        g_PreparedMusicStreamAlgorithm, durationBytes, g_SoundManagerQueue.musicEvent);
    if (result < 0) return -1;
    cache.playing = index;
    return 0;
}
