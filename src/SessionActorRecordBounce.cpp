#include "SessionActorEmissionFields.hpp"
#include "SessionActorRecordCleanup.hpp"
#include "SoundEffectEnqueue.hpp"
#include "AngleMath.hpp"

// Wall reflection control of the record update (dispatched from 004099E0).
// Timed control 4 holds the replacement speed, bounce count/limit and the
// wall mask: 1 top, 2 bottom, 4 left, 8 right, 10h count without reflecting.
static __forceinline SessionActorTimedControl &BounceControl(SessionActorRecordEmissionFields &fields)
{
    return fields.timed[4];
}

int BounceSessionActorRecordTop(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &fields = EmissionFields(record);
    if (fields.position.y < 0.0f)
    {
        if (!(BounceControl(fields).count & 0x10))
        {
            fields.angle = -fields.angle;
            fields.position.y = -fields.position.y;
        }
        return 1;
    }
    return 0;
}

int BounceSessionActorRecordBottom(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &fields = EmissionFields(record);
    if (fields.position.y >= 448.0)
    {
        if (!(BounceControl(fields).count & 0x10))
        {
            fields.angle = -fields.angle;
            fields.position.y = static_cast<float>(448.0 + (448.0 - fields.position.y));
        }
        return 1;
    }
    return 0;
}

int BounceSessionActorRecordLeft(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &fields = EmissionFields(record);
    if (fields.position.x < -192.0f)
    {
        if (!(BounceControl(fields).count & 0x10))
        {
            fields.angle = AddAngles(static_cast<float>(-fields.angle - static_cast<double>(3.1415927f)), 0.0f);
            fields.position.x = static_cast<float>(-384.0 - fields.position.x);
        }
        return 1;
    }
    return 0;
}

int BounceSessionActorRecordRight(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &fields = EmissionFields(record);
    if (fields.position.x >= 192.0f)
    {
        if (!(BounceControl(fields).count & 0x10))
        {
            fields.angle = AddAngles(static_cast<float>(-fields.angle - static_cast<double>(3.1415927f)), 0.0f);
            fields.position.x = static_cast<float>(384.0 - fields.position.x);
        }
        return 1;
    }
    return 0;
}

int BounceSessionActorRecord(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &fields = EmissionFields(record);
    if (!IsSessionActorPositionOutside(&fields.position, 0.0f, 0.0f))
        return 0;
    SessionActorTimedControl &bounce = BounceControl(fields);
    int bounced = 0;
    if ((bounce.count & 1) && BounceSessionActorRecordTop(record)) bounced = 1;
    if ((bounce.count & 2) && BounceSessionActorRecordBottom(record)) bounced = 1;
    if ((bounce.count & 8) && BounceSessionActorRecordRight(record)) bounced = 1;
    if ((bounce.count & 4) && BounceSessionActorRecordLeft(record)) bounced = 1;
    if (bounce.magnitude > -990.0)
        fields.speed = bounce.magnitude;
    reinterpret_cast<SessionActorRecordPolarPair &>(fields.velocity).SetPolar(fields.angle, fields.speed);
    if (bounced)
    {
        ++bounce.duration;
        if (fields.followupSound >= 0)
            QueueMenuSound(fields.followupSound);
    }
    if (bounce.duration >= bounce.limit)
    {
        fields.controlFlags &= ~0x100u;
        return 1;
    }
    return 0;
}
