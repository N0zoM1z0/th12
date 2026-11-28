#include "LaserAnimationDescriptors.hpp"

namespace
{
struct LaserLineSpriteOwner
{
    unsigned char unknown000[0x450];
    short descriptor, variant;
};
typedef char LaserLineSpriteOwnerLayout[(
    offsetof(LaserLineSpriteOwner, descriptor) == 0x450 &&
    offsetof(LaserLineSpriteOwner, variant) == 0x452) ? 1 : -1];
}

int __fastcall SelectLaserLineSprite(AnimationVmExecutionView *vm, int sprite)
{
    const LaserLineSpriteOwner *owner =
        reinterpret_cast<const LaserLineSpriteOwner *>(vm->unknown4b0);
    if (g_LaserAnimationDescriptors[owner->descriptor].sprites[0][0] < 0) return sprite;
    return g_LaserAnimationDescriptors[owner->descriptor].sprites[owner->variant][sprite];
}
