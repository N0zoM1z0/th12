const unsigned char *__stdcall FindSoundWaveChunk(const void *, unsigned int,
    const char *, unsigned int *);
// All four inputs vary independently. Never execute this anchor image.
extern "C" const unsigned char *__stdcall SoundWaveChunkProbe(const void *data,
    unsigned int remaining, const char *tag, unsigned int *chunkBytes)
{
    return FindSoundWaveChunk(data, remaining, tag, chunkBytes);
}
