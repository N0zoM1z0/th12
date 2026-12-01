#include "SoundEffectEnqueue.hpp"
#include <string.h>

namespace
{
// The native initializer clears the whole owner, including the storage after
// the public queue projection. Runtime effect records start at +1988h.
struct SoundManagerInitializationFields
{
    unsigned char unknown000[0x1988];
    SoundEffectRuntimeView runtime[60];
    unsigned char unknown1f28[0x52a0 - 0x1f28];
};
typedef char SoundManagerInitializationLayout[(
    offsetof(SoundManagerInitializationFields, runtime) == 0x1988 &&
    sizeof(SoundManagerInitializationFields) == 0x52a0) ? 1 : -1];
}

SoundManagerQueueView *__cdecl InitializeSoundManagerQueue()
{
    SoundManagerInitializationFields &fields =
        *reinterpret_cast<SoundManagerInitializationFields *>(&g_SoundManagerQueue);
    memset(&fields, 0, sizeof(fields));
    for (int index = 0; index < 60; ++index)
    {
        SoundEffectRuntimeView *record = fields.runtime + index;
        record->unknown004 = static_cast<unsigned int>(-1);
        SoundEffectEnqueueDescriptorView *definition = g_SoundEffectEnqueueDescriptors;
        for (; definition; ++definition)
            if (*reinterpret_cast<const int *>(definition) == index) break;
        record->unknown00c = index;
        record->definition = reinterpret_cast<SoundEffectDefinitionView *>(definition);
    }
    return &g_SoundManagerQueue;
}
