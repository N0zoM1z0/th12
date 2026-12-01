#include "SoundQueue.hpp"
#include "LogBuffer.hpp"
int __stdcall LoadSoundEffect(SoundEffectRuntimeView *, const char *);
const unsigned char *__stdcall FindSoundWaveChunk(const void *, unsigned int *,
    unsigned int, const char *);
extern "C" const char *__stdcall LogBufferProbe(LogBufferView *, const char *,
    LogBufferView *, const char *, unsigned int);

// Independent loader, parser and logging inputs. Never run this anchor image.
extern "C" int __stdcall SoundEffectLoadProbe(SoundEffectRuntimeView *record,
    const char *filename, int operation, const void *data, unsigned int remaining,
    const char *tag, unsigned int *chunkBytes, LogBufferView *logA,
    LogBufferView *logB, unsigned int value)
{
    if (operation == 0)
        return LoadSoundEffect(record, filename);
    if (operation == 1)
        return reinterpret_cast<int>(FindSoundWaveChunk(data, chunkBytes, remaining, tag));
    return reinterpret_cast<int>(LogBufferProbe(logA, tag, logB, filename, value));
}
