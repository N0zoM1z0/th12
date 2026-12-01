#include "SoundEffectEnqueue.hpp"
#include "ErrorLog.hpp"
#include <string.h>

extern "C" HRESULT WINAPI DirectSoundCreate8(const GUID *, SoundDeviceView **,
    SoundUnknownView *);
HRESULT __stdcall ConfigurePrimarySoundFormat(SoundDeviceOwnerView *);
int __stdcall LoadSoundEffect(SoundEffectRuntimeView *, const char *);
extern const char *const g_SoundEffectFilenames[];
extern const char g_SoundDeviceFailedFormat[], g_SoundEffectFailedFormat[];
extern const char g_SoundSetupCompleteFormat[];

namespace
{
struct SoundManagerDeviceFields
{
    SoundDeviceView *device;
    unsigned int unknown004;
    SoundBufferView *silenceBuffer;
    HWND window;
    SoundDeviceOwnerView *owner;
};
struct SoundManagerSetupVolumes
{
    unsigned char unknown000[0x5294];
    int music, effects;
};
struct SoundSetupAssetFields
{
    unsigned int unknown000;
    int assetIndex;
};
typedef char SoundManagerSetupLayout[(
    offsetof(SoundManagerDeviceFields, silenceBuffer) == 8 &&
    offsetof(SoundManagerDeviceFields, window) == 0xc &&
    offsetof(SoundManagerDeviceFields, owner) == 0x10 &&
    offsetof(SoundManagerSetupVolumes, effects) == 0x5298 &&
    offsetof(SoundSetupAssetFields, assetIndex) == 4) ? 1 : -1];

inline SoundEffectRuntimeView *Records(SoundManagerQueueView *manager)
{
    return reinterpret_cast<SoundEffectRuntimeView *>(manager->unknown1988);
}
inline int AssetIndex(int index)
{
    return reinterpret_cast<const SoundSetupAssetFields *>(
        g_SoundEffectEnqueueDescriptors + index)->assetIndex;
}
inline int StopState()
{
    return *reinterpret_cast<const int *>(
        reinterpret_cast<const unsigned char *>(&g_SoundManagerQueue) + 0x5288);
}
}

int __stdcall SetupSoundManager(SoundManagerQueueView *manager, HWND window)
{
    int effectIndex;
    for (int index = 0; index < 60; ++index)
    {
        SoundEffectRuntimeView *record = Records(manager) + index;
        record->unknown004 = static_cast<unsigned int>(-1);
        SoundEffectEnqueueDescriptorView *definition = g_SoundEffectEnqueueDescriptors;
        for (; definition; ++definition)
            if (*reinterpret_cast<const int *>(definition) == index) break;
        record->unknown00c = index;
        record->definition = reinterpret_cast<SoundEffectDefinitionView *>(definition);
    }
    for (int index = 0; index < 12; ++index)
        manager->effects.ids[index] = -1;

    SoundManagerDeviceFields &fields =
        *reinterpret_cast<SoundManagerDeviceFields *>(manager);
    SoundDeviceOwnerView *owner = new SoundDeviceOwnerView();
    fields.owner = owner;
    if (owner->device)
    {
        owner->device->Release();
        owner->device = 0;
    }
    if (DirectSoundCreate8(0, &owner->device, 0) < 0 ||
        owner->device->SetCooperativeLevel(window, 2) < 0)
        goto DeviceFailed;
    {
        ConfigurePrimarySoundFormat(owner);
        fields.device = fields.owner->device;

        SoundWaveFormatView format;
        memset(&format, 0, sizeof(format));
        SoundBufferDescription description;
        memset(&description, 0, sizeof(description));
        format.formatTag = 1;
        format.channels = 2;
        format.extraBytes = 0;
        format.bitsPerSample = 16;
        format.blockAlign = 4;
        format.samplesPerSecond = 44100;
        format.bytesPerSecond = 176400;
        description.size = sizeof(description);
        description.flags = 0x8008;
        description.bytes = 0x8000;
        description.format = &format;
        manager->thread = 0;
        if (fields.device->CreateSoundBuffer(&description, &fields.silenceBuffer, 0) < 0)
            goto GeneralFailed;
        void *first, *second;
        DWORD firstBytes, secondBytes;
        if (fields.silenceBuffer->Lock(0, 0x8000, &first, &firstBytes,
            &second, &secondBytes, 0) < 0)
            goto GeneralFailed;
        memset(first, 0, 0x8000);
        fields.silenceBuffer->Unlock(first, firstBytes, second, secondBytes);
        fields.silenceBuffer->Play(0, 0, 1);
        SoundManagerSetupVolumes &volumes =
            *reinterpret_cast<SoundManagerSetupVolumes *>(manager);
        volumes.music = 100;
        volumes.effects = 100;
        SetTimer(window, 0, 250, 0);
        fields.window = window;
        for (effectIndex = 0; effectIndex < 60; ++effectIndex)
        {
            if (StopState() == 2)
                goto GeneralFailed;
            if (LoadSoundEffect(Records(&g_SoundManagerQueue) + effectIndex,
                g_SoundEffectFilenames[AssetIndex(effectIndex)]))
                goto SoundLoadFailed;
        }
        AppendLog(&g_RuntimeLog.buffer, g_SoundSetupCompleteFormat);
        return 0;
    }

DeviceFailed:
    AppendLog(&g_RuntimeLog.buffer, g_SoundDeviceFailedFormat);
    owner = fields.owner;
    if (owner)
    {
        if (owner->device)
        {
            owner->device->Release();
            owner->device = 0;
        }
        delete owner;
        fields.owner = 0;
    }
GeneralFailed:
    return -1;

SoundLoadFailed:
    AppendLog(&g_RuntimeLog.buffer, g_SoundEffectFailedFormat,
        g_SoundEffectFilenames[AssetIndex(effectIndex)]);
    return -1;
}
