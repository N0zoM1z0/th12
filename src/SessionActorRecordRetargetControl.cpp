#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SecondaryActorGeometry.hpp"
#include "AngleMath.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
typedef char RetargetControlLayout[(
    offsetof(SessionActorRecordEmissionFields, timed) + 3 * sizeof(SessionActorTimedControl) == 0x79c &&
    offsetof(SessionActorTimedControl, magnitude) == 0x14 &&
    offsetof(SessionActorTimedControl, duration) == 0x28 &&
    offsetof(SessionActorTimedControl, count) == 0x30) ? 1 : -1];
}

int StepSessionActorRecordControl20(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    const int duration = self.timed[3].duration;
    float stepSpeed;
    if (self.timed[3].time.current >= duration)
    {
        if (self.followupSound >= 0) QueueMenuSound(0, self.followupSound);
        ++self.timed[3].count;
        self.angle = AddAngles(SecondaryActorReferenceAngle(&self.position), self.timed[3].angle);
        self.speed = self.timed[3].magnitude;
        stepSpeed = self.speed;
        self.timed[3].time.SetFrame(-1);
        if (self.timed[3].count >= self.timed[3].limit)
        {
            reinterpret_cast<SessionActorRecordPolarPair *>(&self.velocity)->SetPolar(self.angle, stepSpeed);
            self.controlFlags &= ~0x20u;
            return 1;
        }
    }
    else
    {
        const double speed = self.speed;
        stepSpeed = static_cast<float>(speed - speed * self.timed[3].time.fraction / duration);
    }
    reinterpret_cast<SessionActorRecordPolarPair *>(&self.velocity)->SetPolar(self.angle, stepSpeed);
    AdvanceStageTimer(&self.timed[3].time);
    return 0;
}
