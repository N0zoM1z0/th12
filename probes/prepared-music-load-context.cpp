#include "MusicStream.hpp"
#include "RuntimeCritical.hpp"

extern "C" HRESULT __stdcall MemoryMusicProbe(int, SoundManagerQueueView *,
    MusicControllerView *, SoundBufferView *, MusicDecoderView *, BOOL *, void *,
    DWORD, DWORD *, SoundTrackRecord *, const char *, int);

// Actual prepared-music graph plus independent runtime lock inputs. Never run.
extern "C" HRESULT __stdcall PreparedMusicLoadProbe(int operation,
    SoundManagerQueueView *manager, MusicControllerView *music, SoundBufferView *buffer,
    MusicDecoderView *decoder, BOOL *restored, void *data, DWORD bytes, DWORD *read,
    SoundTrackRecord *record, const char *filename, int setting, MainRuntimeView *runtime)
{
    if (operation == -4)
    {
        LeaveRuntimeCriticalSection(runtime, setting);
        return 0;
    }
    return MemoryMusicProbe(operation, manager, music, buffer, decoder, restored,
        data, bytes, read, record, filename, setting);
}
