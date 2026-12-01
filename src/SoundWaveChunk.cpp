#include <string.h>

namespace
{
struct SoundWaveChunkHeader
{
    char tag[4];
    unsigned int bytes;
};
typedef char SoundWaveChunkHeaderSize[(sizeof(SoundWaveChunkHeader) == 8) ? 1 : -1];
}

const unsigned char *__stdcall FindSoundWaveChunk(const void *data,
    unsigned int *chunkBytes, unsigned int remaining, const char *tag)
{
    const unsigned char *cursor = static_cast<const unsigned char *>(data);
    while (remaining > 0)
    {
        const SoundWaveChunkHeader *chunk =
            reinterpret_cast<const SoundWaveChunkHeader *>(cursor);
        *chunkBytes = chunk->bytes;
        if (strncmp(chunk->tag, tag, 4) == 0)
            return cursor + sizeof(SoundWaveChunkHeader);
        remaining -= *chunkBytes + sizeof(SoundWaveChunkHeader);
        cursor += *chunkBytes + sizeof(SoundWaveChunkHeader);
    }
    return 0;
}
