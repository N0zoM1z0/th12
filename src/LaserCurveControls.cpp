#include "LaserDataConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SessionObjectPolar.hpp"
#include "StageTween.hpp"
#include "StageSceneDrawing.hpp"
#include "AngleMath.hpp"

// Curve-family control slots. Like the actor-record controls, each 34h laser
// record starting at +84h is a timed control (timer, magnitude, angle,
// vector, duration, limit, count); the constructor's per-record timer clears
// at +94h+n*34h agree. Control flags are at +430h.
struct LaserCurveControlFieldsView
{
    unsigned char unknown000[0x5c];
    SessionObjectPolarPair velocity;
    unsigned char unknown064[4];
    float angle;
    unsigned char unknown06c[8];
    float speed;
    unsigned char unknown078[0xc];
    SessionActorTimedControl controls[17];
    unsigned char unknown3f8[0x38];
    unsigned int controlFlags;
};
typedef char LaserCurveControlLayout[(offsetof(LaserCurveControlFieldsView, angle) == 0x68 &&
    offsetof(LaserCurveControlFieldsView, speed) == 0x74 &&
    offsetof(LaserCurveControlFieldsView, controls) == 0x84 &&
    offsetof(LaserCurveControlFieldsView, controlFlags) == 0x430) ? 1 : -1];

static __forceinline LaserCurveControlFieldsView &CurveControls(LaserCurveInf *self)
{
    return *reinterpret_cast<LaserCurveControlFieldsView *>(self);
}

// Flag 8: turn and accelerate for the control-2 duration.
int LaserCurveInf::Slot30()
{
    LaserCurveControlFieldsView &fields = CurveControls(this);
    if (fields.controls[2].time.current >= fields.controls[2].duration)
    {
        fields.controlFlags &= ~8u;
        return 1;
    }
    volatile float &storedAngle = fields.angle;
    storedAngle = AddAngles(storedAngle, fields.controls[2].angle * g_AnimationTimeScale);
    float speed = fields.controls[2].magnitude * g_AnimationTimeScale + fields.speed;
    fields.speed = speed;
    fields.velocity.SetPolar(storedAngle, speed);
    AdvanceStageTimer(&fields.controls[2].time);
    return 0;
}

// Flag 400h: wait until the control-12 timer runs out.
int LaserCurveInf::Slot50()
{
    LaserCurveControlFieldsView &fields = CurveControls(this);
    AddStageTimerOffset(&fields.controls[12].time, -1.0f);
    if (fields.controls[12].time.current <= 0)
    {
        fields.controlFlags ^= 0x400;
        return 1;
    }
    return 0;
}
