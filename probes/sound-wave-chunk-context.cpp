const unsigned char *__stdcall FindSoundWaveChunk(const void *, unsigned int *,
    unsigned int, const char *);
// All four inputs vary independently. Never execute this anchor image.
extern "C" const unsigned char *__stdcall SoundWaveChunkProbe(const void *data,
    unsigned int remaining, const char *tag, unsigned int *chunkBytes)
{
    return FindSoundWaveChunk(data, chunkBytes, remaining, tag);
}
