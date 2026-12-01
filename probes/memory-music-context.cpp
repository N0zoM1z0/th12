#include "MusicStream.hpp"

int __stdcall StartPreparedMusic(int index);
extern "C" HRESULT __stdcall FileMusicSetupProbe(int, SoundManagerQueueView *,
    MusicControllerView *, SoundBufferView *, MusicDecoderView *, BOOL *, void *,
    DWORD, DWORD *, SoundTrackRecord *, const char *, int);

// Real memory-start index plus independent file/music providers. Never run.
extern "C" HRESULT __stdcall MemoryMusicProbe(int operation,
    SoundManagerQueueView *manager, MusicControllerView *music, SoundBufferView *buffer,
    MusicDecoderView *decoder, BOOL *restored, void *data, DWORD bytes, DWORD *read,
    SoundTrackRecord *record, const char *filename, int setting)
{
    if (operation == -3)
        return StartPreparedMusic(setting);
    return FileMusicSetupProbe(operation, manager, music, buffer, decoder, restored,
        data, bytes, read, record, filename, setting);
}
