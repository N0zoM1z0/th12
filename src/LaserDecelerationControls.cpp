#include "LaserDataConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SessionObjectPolar.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
struct LaserDecelerationFields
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
typedef char LaserDecelerationLayout[(
    offsetof(LaserDecelerationFields, controls) == 0x84 &&
    offsetof(LaserDecelerationFields, controlFlags) == 0x430) ? 1 : -1];
}

// Flag 10h: decelerate between successive angle/speed resets.
int LaserLineInf::Slot34()
{
    LaserDecelerationFields &fields = *reinterpret_cast<LaserDecelerationFields *>(this);
    int duration = fields.controls[3].duration;
    float speed;
    if (fields.controls[3].time.current >= duration)
    {
        int sound = *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(this) + 0x638);
        if (sound >= 0) QueueMenuSound(sound);
        ++fields.controls[3].count;
        fields.angle += fields.controls[3].angle;
        speed = fields.speed = fields.controls[3].magnitude;
        fields.controls[3].time.SetFrame(-1);
        if (fields.controls[3].count >= fields.controls[3].limit)
        {
            fields.velocity.SetPolar(fields.angle, speed);
            fields.controlFlags &= ~0x10u;
            return 1;
        }
    }
    else
        speed = fields.speed - fields.speed * fields.controls[3].time.fraction / duration;
    fields.velocity.SetPolar(fields.angle, speed);
    AdvanceStageTimer(&fields.controls[3].time);
    return 0;
}

// Flag 10h: decelerate between successive angle/speed resets.
int LaserCurveInf::Slot34()
{
    LaserDecelerationFields &fields = *reinterpret_cast<LaserDecelerationFields *>(this);
    int duration = fields.controls[3].duration;
    float speed;
    if (fields.controls[3].time.current >= duration)
    {
        int sound = *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(this) + 0x630);
        if (sound >= 0) QueueMenuSound(sound);
        ++fields.controls[3].count;
        fields.angle += fields.controls[3].angle;
        speed = fields.speed = fields.controls[3].magnitude;
        fields.controls[3].time.SetFrame(-1);
        if (fields.controls[3].count >= fields.controls[3].limit)
        {
            fields.velocity.SetPolar(fields.angle, speed);
            fields.controlFlags &= ~0x10u;
            return 1;
        }
    }
    else
        speed = fields.speed - fields.speed * fields.controls[3].time.fraction / duration;
    fields.velocity.SetPolar(fields.angle, speed);
    AdvanceStageTimer(&fields.controls[3].time);
    return 0;
}
