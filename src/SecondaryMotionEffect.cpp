#include "SecondaryMotionEffect.hpp"

namespace
{
// The native copy distinguishes aggregate XYZ copies from the six scalar float
// assignments. This view preserves that sequence without a nominal-class claim.
struct MotionEffectRecord : SecondaryMotionView
{
    MotionEffectRecord &operator=(const SecondaryMotionView &other)
    {
        position=other.position;
        velocity=other.velocity;
        speed=other.speed;
        angle=other.angle;
        radius=other.radius;
        radialVelocity=other.radialVelocity;
        tilt=other.tilt;
        ellipseRatio=other.ellipseRatio;
        flags=other.flags;
        return *this;
    }
};
typedef char MotionEffectRecordSize[(sizeof(MotionEffectRecord)==0x34)?1:-1];
}

int __fastcall InitializeSecondaryMotionEffect(SceneAnimationVmView *vm,const SecondaryMotionView *input)
{
    MotionEffectRecord *record=new MotionEffectRecord;
    vm->generatedVertices=record;
    *record=*input;
    vm->offset=record->position;
    return 0;
}
