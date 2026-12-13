#include "LaserDataConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;
namespace
{
struct VectorFields
{
    unsigned char prefix[0x5c];
    CameraVector velocity;
    float angle;
    unsigned char unknown06c[8];
    float speed;
    unsigned char unknown078[0xc];
    SessionActorTimedControl controls[17];
    unsigned char unknown3f8[0x38];
    unsigned int flags;
};
typedef char VectorFieldsLayout[(offsetof(VectorFields, controls) == 0x84 &&
    offsetof(VectorFields, flags) == 0x430) ? 1 : -1];
template<class Laser> void Check()
{
    union Storage { double alignment; unsigned char bytes[sizeof(Laser)]; } storage;
    memset(&storage, 0, sizeof(storage));
    Laser &laser = *reinterpret_cast<Laser *>(storage.bytes);
    VectorFields &fields = *reinterpret_cast<VectorFields *>(&laser);
    SessionActorTimedControl &control = fields.controls[1];
    SetStageTimer(&control.time, 0);
    control.duration = 2;
    fields.flags = 0x804;
    fields.speed = 3;
    control.magnitude = 4;
    fields.velocity.x = 1; fields.velocity.y = -2; fields.velocity.z = 3;
    control.vector.x = 2; control.vector.y = 4; control.vector.z = 6;
    g_AnimationTimeScale = 0.5f;
    assert(laser.Laser::Slot2c() == 0);
    assert(fields.speed == 5 && fields.velocity.x == 2 && fields.velocity.y == 0 && fields.velocity.z == 6);
    assert(fields.angle == 0 && control.time.current == 0 && control.time.fraction == 0.5f);
    assert(fields.flags == 0x804);
    g_AnimationTimeScale = 1.0f;
    assert(laser.Laser::Slot2c() == 0);
    assert(fields.speed == 9 && fields.velocity.x == 4 && fields.velocity.y == 4 && fields.velocity.z == 12);
    assert(fabs(fields.angle - atan2f(4,4)) < 0.000001f && control.time.current == 1);
    control.time.current = 2;
    assert(laser.Laser::Slot2c() == 1 && fields.flags == 0x800);
    assert(fields.speed == 9 && fields.velocity.z == 12 && control.time.current == 2);
    SetStageTimer(&control.time, 0);
    fields.velocity.x = 0.0001f; fields.velocity.y = -0.0001f;
    fields.angle = 2.0f;
    control.vector.x = control.vector.y = control.vector.z = 0;
    assert(laser.Laser::Slot2c() == 0 && fields.angle == 2.0f);
}
}
int main()
{
    Check<LaserLineInf>();
    Check<LaserCurveInf>();
    return 0;
}
