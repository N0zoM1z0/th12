#include "SoundQueue.hpp"
#include "LogBuffer.hpp"
int __stdcall SetupSoundManager(SoundManagerQueueView *, HWND);
extern "C" int __stdcall SoundEffectLoadProbe(SoundEffectRuntimeView *,
    const char *, int, const void *, unsigned int, const char *, unsigned int *,
    LogBufferView *, LogBufferView *, unsigned int);

// Independent setup and actual-provider inputs; never run this anchor image.
extern "C" int __stdcall SoundManagerSetupProbe(SoundManagerQueueView *manager,
    HWND window, int operation, SoundEffectRuntimeView *record, const char *filename,
    const void *data, unsigned int remaining, const char *tag, unsigned int *chunkBytes,
    LogBufferView *logA, LogBufferView *logB, unsigned int value)
{
    if (operation == 0)
        return SetupSoundManager(manager, window);
    return SoundEffectLoadProbe(record, filename, operation - 1, data, remaining,
        tag, chunkBytes, logA, logB, value);
}
