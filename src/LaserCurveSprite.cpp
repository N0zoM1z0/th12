#include "LaserAnimationDescriptors.hpp"

namespace
{
struct LaserCurveSpriteOwner
{
    unsigned char unknown000[0x452];
    short variant;
};
typedef char LaserCurveSpriteOwnerLayout[(
    offsetof(LaserCurveSpriteOwner, variant) == 0x452) ? 1 : -1];
}

int __fastcall SelectLaserCurveSprite(AnimationVmExecutionView *vm, int)
{
    const LaserCurveSpriteOwner *owner =
        reinterpret_cast<const LaserCurveSpriteOwner *>(vm->unknown4b0);
    return owner->variant + 0x1e0;
}
