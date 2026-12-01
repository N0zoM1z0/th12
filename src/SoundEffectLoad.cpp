#include "SoundQueue.hpp"
#include "ErrorLog.hpp"
#include <stdlib.h>
#include <string.h>

const unsigned char *__stdcall FindSoundWaveChunk(const void *, unsigned int *,
    unsigned int, const char *);
void __cdecl TraceSoundQueue(const char *format, ...);
extern const char g_SoundRiffTag[], g_SoundWaveTag[];
extern const char g_SoundFormatChunkTag[], g_SoundDataChunkTag[];
extern const char g_SoundNotRiffFormat[], g_SoundMissingChunkFormat[];
extern const char g_SoundCreateBufferTrace[];

namespace
{
struct SoundEffectAssetFields
{
    unsigned int unknown000;
    int assetIndex;
};
typedef char SoundEffectAssetOffset[(offsetof(SoundEffectAssetFields, assetIndex) == 4) ? 1 : -1];

inline int AssetIndex(const SoundEffectRuntimeView *record)
{
    return reinterpret_cast<const SoundEffectAssetFields *>(record->definition)->assetIndex;
}
inline SoundEffectRuntimeView *EffectRecords()
{
    return reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
}
inline unsigned char *&WaveData(int asset)
{
    return reinterpret_cast<unsigned char **>(
        reinterpret_cast<unsigned char *>(&g_SoundManagerQueue) + 0x1f28)[asset];
}
inline int &SoundStopState()
{
    return *reinterpret_cast<int *>(
        reinterpret_cast<unsigned char *>(&g_SoundManagerQueue) + 0x5288);
}
inline SoundDeviceView *Device()
{
    return reinterpret_cast<SoundDeviceOwnerView *>(&g_SoundManagerQueue)->device;
}
__forceinline void ReleaseWaveData(SoundEffectRuntimeView *record)
{
    unsigned char *data = WaveData(AssetIndex(record));
    if (data)
    {
        free(data);
        WaveData(AssetIndex(record)) = 0;
    }
}
}

int __stdcall LoadSoundEffect(SoundEffectRuntimeView *record, const char *filename)
{
    if (!g_SoundManagerQueue.enabled)
        return 0;
    if (record->buffer)
    {
        record->buffer->Release();
        record->buffer = 0;
    }
    for (int index = 0; index < static_cast<int>(record->unknown00c); ++index)
    {
        if (AssetIndex(EffectRecords() + index) == AssetIndex(record))
        {
            Device()->DuplicateSoundBuffer(EffectRecords()[index].buffer, &record->buffer);
            return 0;
        }
    }
    while (!WaveData(AssetIndex(record)))
    {
        Sleep(10);
        if (SoundStopState() == 2)
            return 0;
    }
    {
        const unsigned char *cursor = WaveData(AssetIndex(record));
        if (strncmp(reinterpret_cast<const char *>(cursor), g_SoundRiffTag, 4))
        {
            AppendLog(&g_RuntimeLog.buffer, g_SoundNotRiffFormat, filename);
            goto Failed;
        }
        cursor += 4;
        unsigned int containerBytes = *reinterpret_cast<const unsigned int *>(cursor);
        cursor += 4;
        if (strncmp(reinterpret_cast<const char *>(cursor), g_SoundWaveTag, 4))
        {
            AppendLog(&g_RuntimeLog.buffer, g_SoundMissingChunkFormat, filename);
            goto Failed;
        }
        cursor += 4;
        unsigned int chunkBytes;
        const unsigned char *chunk = FindSoundWaveChunk(cursor, &chunkBytes,
            containerBytes - 12, g_SoundFormatChunkTag);
        if (!chunk)
        {
            AppendLog(&g_RuntimeLog.buffer, g_SoundMissingChunkFormat, filename);
            goto Failed;
        }
        SoundWaveFormatView format = *reinterpret_cast<const SoundWaveFormatView *>(chunk);
        const unsigned char *samples = FindSoundWaveChunk(cursor, &chunkBytes,
            containerBytes - 12, g_SoundDataChunkTag);
        if (!samples)
        {
            AppendLog(&g_RuntimeLog.buffer, g_SoundMissingChunkFormat, filename);
            goto Failed;
        }
        SoundBufferDescription description;
        memset(&description, 0, sizeof(description));
        description.size = sizeof(description);
        description.flags = 0x80c8;
        description.bytes = chunkBytes;
        description.format = &format;
        if (Device()->CreateSoundBuffer(&description, &record->buffer, 0) < 0)
            goto Failed;
        void *first, *second;
        DWORD firstBytes, secondBytes;
        if (record->buffer->Lock(0, chunkBytes, &first, &firstBytes,
            &second, &secondBytes, 0) < 0)
            goto Failed;
        memcpy(first, samples, firstBytes);
        if (secondBytes)
            memcpy(second, samples + firstBytes, secondBytes);
        record->buffer->Unlock(first, firstBytes, second, secondBytes);
    }
    ReleaseWaveData(record);
    TraceSoundQueue(g_SoundCreateBufferTrace, filename);
    return 0;

Failed:
    ReleaseWaveData(record);
    return -1;
}
