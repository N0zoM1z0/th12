#include "SoundQueue.hpp"
#include "SoundManagerThread.hpp"
#include "LogBuffer.hpp"

int __stdcall StartSoundManager(HWND);
extern "C" int __stdcall SoundManagerSetupProbe(SoundManagerQueueView *, HWND,
    int, SoundEffectRuntimeView *, const char *, const void *, unsigned int,
    const char *, unsigned int *, LogBufferView *, LogBufferView *, unsigned int);

// Address-taking startup and independent setup/provider inputs retain their
// actual call boundaries. This diagnostic image is never a runnable game.
extern "C" int __stdcall SoundManagerThreadProbe(SoundManagerQueueView *manager,
    HWND window, int operation, SoundEffectRuntimeView *record, const char *filename,
    const void *data, unsigned int remaining, const char *tag, unsigned int *chunkBytes,
    LogBufferView *logA, LogBufferView *logB, unsigned int value)
{
    if (operation == -1)
        return StartSoundManager(window);
    if (operation == -2)
    {
        SoundManagerThread();
        return 0;
    }
    return SoundManagerSetupProbe(manager, window, operation, record, filename,
        data, remaining, tag, chunkBytes, logA, logB, value);
}
