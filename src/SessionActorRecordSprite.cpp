#include "SessionActorEmission.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "LaserAnimationDescriptors.hpp"

namespace
{
struct RecordSpriteFields
{
    unsigned char unknown000[0x9f4];
    short descriptor, variant;
};
typedef char RecordSpriteLayout[(
    offsetof(RecordSpriteFields, descriptor) == 0x9f4 &&
    offsetof(RecordSpriteFields, variant) == 0x9f6 &&
    sizeof(RecordSpriteFields) == sizeof(SessionActorFileRecordView)) ? 1 : -1];
}

int __fastcall SelectSessionActorRecordSprite(AnimationVmExecutionView *vm, int sprite)
{
    const RecordSpriteFields *record =
        reinterpret_cast<const RecordSpriteFields *>(vm->unknown4b0);
    if (g_LaserAnimationDescriptors[record->descriptor].sprites[0][0] < 0) return sprite;
    return g_LaserAnimationDescriptors[record->descriptor].sprites[record->variant][sprite];
}
