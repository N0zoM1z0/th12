#include "SoundEffectEnqueue.hpp"

__declspec(noinline) void __fastcall QueueMenuSound(int ignoredContext, int sound)
{
    (void)ignoredContext;
    const int value = g_SoundEffectEnqueueDescriptors[sound].enqueueValue;
    int index = 0;
    int *slot = g_SoundManagerQueue.effects.ids;
    for (;;)
    {
        if (*slot >= 0)
        {
            if (*slot == sound)
            {
                const int count = g_SoundManagerQueue.effects.counts[index];
                if (count < 128)
                {
                    g_SoundManagerQueue.effects.pans[index][count] = 0;
                    int *countSlot = &g_SoundManagerQueue.effects.counts[index];
                    *countSlot = *countSlot + 1;
                }
                return;
            }
            ++slot;
            ++index;
            if (reinterpret_cast<long>(slot) < reinterpret_cast<long>(
                g_SoundManagerQueue.effects.ids + 12))
                continue;
            return;
        }
        if (index < 12)
        {
            g_SoundManagerQueue.effects.ids[index] = sound;
            g_SoundManagerQueue.effects.pans[index][0] = 0;
            int *countSlot = &g_SoundManagerQueue.effects.counts[index];
            *countSlot = *countSlot + 1;
            SoundEffectRuntimeView *effects = reinterpret_cast<SoundEffectRuntimeView *>(
                g_SoundManagerQueue.unknown1988);
            effects[sound].unknown004 = static_cast<unsigned int>(value);
        }
        return;
    }
}

void __stdcall QueueMenuSound(int sound)
{
    QueueMenuSound(0, sound);
}

void __stdcall QueuePositionedSound(int sound, float horizontalOffset)
{
    int value = g_SoundEffectEnqueueDescriptors[sound].enqueueValue;
    int pan = static_cast<int>(horizontalOffset * 1000.0 / 192.0);
    int index;
    int *slot = g_SoundManagerQueue.effects.ids;
    for (index = 0; index < 12; ++index, ++slot)
    {
        if (*slot < 0) break;
        if (*slot == sound)
        {
            int count = g_SoundManagerQueue.effects.counts[index];
            if (count < 128)
            {
                g_SoundManagerQueue.effects.pans[index][count] = pan;
                ++g_SoundManagerQueue.effects.counts[index];
            }
            return;
        }
    }
    if (index < 12)
    {
        g_SoundManagerQueue.effects.ids[index] = sound;
        g_SoundManagerQueue.effects.pans[index][0] = pan;
        ++g_SoundManagerQueue.effects.counts[index];
        SoundEffectRuntimeView *effects = reinterpret_cast<SoundEffectRuntimeView *>(
            g_SoundManagerQueue.unknown1988);
        effects[sound].unknown004 = static_cast<unsigned int>(value);
    }
}

void __stdcall RequestSoundEffectStop(int sound)
{
    if (sound < 0)
    {
        SoundEffectRuntimeView *effects = reinterpret_cast<SoundEffectRuntimeView *>(
            g_SoundManagerQueue.unknown1988);
        for (int index = 0; index < 60; ++index)
        {
            SoundBufferView *buffer = effects[index].buffer;
            effects[index].wasPlaying = 0;
            if (buffer)
            {
                DWORD status;
                buffer->GetStatus(&status);
                effects[index].wasPlaying = status & 1;
                effects[index].buffer->Stop();
            }
        }
        return;
    }
    int index;
    int *slot = g_SoundManagerQueue.effects.ids;
    for (index = 0; index < 12; ++index, ++slot)
    {
        if (*slot < 0) break;
        if (*slot == sound)
        {
            g_SoundManagerQueue.effects.counts[index] = -1;
            return;
        }
    }
    if (index < 12)
    {
        g_SoundManagerQueue.effects.ids[index] = sound;
        g_SoundManagerQueue.effects.counts[index] = -1;
    }
}
