#pragma once
#include "SoundQueue.hpp"

// The descriptor's complete 20-byte stride is observed by the producers.
// Existing playback consumes only its independently reviewed prefix fields.
struct SoundEffectEnqueueDescriptorView
{
    unsigned char unknown000[8];
    short volume, enqueueValue;
    DWORD playFlags;
    unsigned int unknown010;
};
typedef char SoundEnqueueDescriptorLayout[(sizeof(SoundEffectEnqueueDescriptorView) == 20 &&
    offsetof(SoundEffectEnqueueDescriptorView, enqueueValue) == 0x0a) ? 1 : -1];
typedef char SoundEnqueueRuntimeOffset[(offsetof(SoundManagerQueueView, unknown1988) == 0x1988 &&
    offsetof(SoundEffectRuntimeView, unknown004) == 4) ? 1 : -1];
extern SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[];

// Native queue producer receives its ignored context in ECX and sound id in EDX.
void __fastcall QueueMenuSound(int ignoredContext, int sound);
void __stdcall QueueMenuSound(int sound);
void __stdcall QueuePositionedSound(int sound, float horizontalOffset);
void __stdcall RequestSoundEffectStop(int sound);
