#include "SoundQueue.hpp"
#include <stdlib.h>

void __stdcall ClosePreparedMusic(SoundManagerQueueView *);

namespace
{
struct SoundManagerReleaseFields
{
    SoundDeviceView *device;
    unsigned int unknown004;
    SoundBufferView *silenceBuffer;
    HWND window;
    SoundDeviceOwnerView *owner;
    unsigned char unknown014[0x18c0 - 0x14];
    void *musicData[16];
    unsigned char unknown1900[0x1984 - 0x1900];
    SoundTrackRecord *records;
    SoundEffectRuntimeView effects[60];
    void *effectData[49];
};
typedef char SoundManagerReleaseLayout[(
    offsetof(SoundManagerReleaseFields, owner) == 0x10 &&
    offsetof(SoundManagerReleaseFields, musicData) == 0x18c0 &&
    offsetof(SoundManagerReleaseFields, records) == 0x1984 &&
    offsetof(SoundManagerReleaseFields, effects) == 0x1988 &&
    offsetof(SoundManagerReleaseFields, effectData) == 0x1f28 &&
    sizeof(SoundManagerReleaseFields) == 0x1fec) ? 1 : -1];
inline void DeleteDeviceOwner(SoundDeviceOwnerView *owner)
{
    if (owner->device)
    {
        owner->device->Release();
        owner->device = 0;
    }
    delete owner;
}
}

int __cdecl ReleaseSoundManager()
{
    SoundManagerReleaseFields &fields =
        *reinterpret_cast<SoundManagerReleaseFields *>(&g_SoundManagerQueue);
    if (fields.records)
    {
        free(fields.records);
        fields.records = 0;
    }
    for (int index = 0; index < 60; ++index)
    {
        SoundEffectRuntimeView &effect = fields.effects[index];
        if (effect.buffer)
        {
            effect.buffer->Release();
            effect.buffer = 0;
        }
    }
    for (int index = 0; index < 49; ++index)
    {
        if (fields.effectData[index])
        {
            free(fields.effectData[index]);
            fields.effectData[index] = 0;
        }
    }
    if (fields.owner)
    {
        KillTimer(fields.window, 1);
        ClosePreparedMusic(&g_SoundManagerQueue);
        fields.device = 0;
        fields.silenceBuffer->Stop();
        if (fields.silenceBuffer)
        {
            fields.silenceBuffer->Release();
            fields.silenceBuffer = 0;
        }
        if (g_SoundManagerQueue.musicController)
        {
            delete g_SoundManagerQueue.musicController;
            g_SoundManagerQueue.musicController = 0;
        }
        if (fields.owner)
        {
            DeleteDeviceOwner(fields.owner);
            fields.owner = 0;
        }
        for (int index = 0; index < 16; ++index)
        {
            if (fields.musicData[index])
            {
                free(fields.musicData[index]);
                fields.musicData[index] = 0;
            }
        }
    }
    return 0;
}
