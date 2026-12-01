#include "SoundQueue.hpp"
#include "MainRuntime.hpp"

int __cdecl StopSoundManager();

namespace
{
struct SoundEffectSettingsBytes
{
    unsigned char unknown000[0x1e8];
    signed char volume, enabled;
};
struct SoundEffectManagerFields
{
    unsigned char unknown000[0x5294];
    int volume, enabled, attenuation;
};
typedef char SoundEffectSettingsLayout[(
    offsetof(SoundEffectSettingsBytes, volume) == 0x1e8 &&
    offsetof(SoundEffectSettingsBytes, enabled) == 0x1e9 &&
    offsetof(SoundEffectManagerFields, volume) == 0x5294 &&
    offsetof(SoundEffectManagerFields, attenuation) == 0x529c &&
    sizeof(SoundEffectManagerFields) == 0x52a0) ? 1 : -1];
}

int __stdcall ResetSoundManagerEffects(SoundManagerQueueView *self)
{
    for (int index = 0; index < 12; ++index)
        self->effects.ids[index] = -1;
    StopSoundManager();
    if (!self->enabled)
        return -1;
    if (reinterpret_cast<SoundDeviceOwnerView *>(self)->device)
    {
        const SoundEffectSettingsBytes &settings =
            *reinterpret_cast<const SoundEffectSettingsBytes *>(&g_MainRuntime);
        SoundEffectManagerFields &fields =
            *reinterpret_cast<SoundEffectManagerFields *>(self);
        fields.volume = settings.volume;
        fields.enabled = settings.enabled;
        if (fields.enabled)
        {
            float value = static_cast<float>(fields.volume / 100.0);
            value = 1.0f - value;
            value *= value;
            value *= value;
            value = 1.0f - value;
            fields.attenuation = -5000 - static_cast<int>(value * -5000.0);
        }
        else
            fields.attenuation = -10000;
    }
    return 0;
}
