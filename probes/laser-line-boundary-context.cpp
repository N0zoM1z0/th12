#include "LaserDataConstruction.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SoundEffectEnqueue.hpp"

float g_AnimationTimeScale = 1.0f;
void *g_SessionOwner44f4;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];

extern "C" int __stdcall LaserLineBoundaryProbe(LaserLineInf *self)
{
    return self->LaserLineInf::Slot40();
}
