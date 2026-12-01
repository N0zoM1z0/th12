#include "MusicStream.hpp"

int __stdcall InitializeFileMusicStream(SoundManagerQueueView *);
extern "C" int __stdcall SoundDispatchProbe(int, SoundManagerQueueView *, const char *);
extern "C" HRESULT __stdcall MusicStreamProbe(int, MusicControllerView *,
    SoundBufferView *, MusicDecoderView *, BOOL *, void *, DWORD, DWORD *,
    SoundTrackRecord *, const char *, int);

// Actual initialization and independent music/close inputs. Never run this image.
extern "C" HRESULT __stdcall FileMusicSetupProbe(int operation,
    SoundManagerQueueView *manager, MusicControllerView *music, SoundBufferView *buffer,
    MusicDecoderView *decoder, BOOL *restored, void *data, DWORD bytes, DWORD *read,
    SoundTrackRecord *record, const char *filename, int setting)
{
    if (operation == -1)
        return InitializeFileMusicStream(manager);
    if (operation == -2)
        return SoundDispatchProbe(setting, manager, filename);
    return MusicStreamProbe(operation, music, buffer, decoder, restored, data,
        bytes, read, record, filename, setting);
}
