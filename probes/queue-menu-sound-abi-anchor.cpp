#include "SoundEffectEnqueue.hpp"

int __cdecl QueueMenuSoundAbiAnchor(int context, int sound)
{
    QueueMenuSound(context, sound);
    return 0;
}
