#include "SoundQueue.hpp"
int __stdcall ResetSoundManagerEffects(SoundManagerQueueView *self);
// Independent receiver; this address-anchor diagnostic is never executed.
extern "C" int __stdcall SoundManagerEffectsProbe(SoundManagerQueueView *self)
{
    return ResetSoundManagerEffects(self);
}
