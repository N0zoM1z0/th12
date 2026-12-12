#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include "AngleMath.hpp"

namespace
{
typedef char AccelerationControlLayout[(
    offsetof(SessionActorRecordEmissionFields, timed) == 0x700 &&
    offsetof(SessionActorRecordEmissionFields, timed) + 2 * sizeof(SessionActorTimedControl) == 0x768 &&
    offsetof(SessionActorTimedControl, magnitude) == 0x14 &&
    offsetof(SessionActorTimedControl, angle) == 0x18 &&
    offsetof(SessionActorTimedControl, duration) == 0x28) ? 1 : -1];
}

int StepSessionActorRecordControl01(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    if (self.timed[0].time.current <= 16)
    {
        float boost = static_cast<float>(5.0 - self.timed[0].time.fraction * 5.0 * 0.0625);
        boost += self.speed;
        reinterpret_cast<SessionActorRecordPolarPair *>(&self.velocity)->SetPolar(self.angle, boost);
        AdvanceStageTimer(&self.timed[0].time);
        return 0;
    }
    self.controlFlags ^= 1u;
    return 1;
}

int StepSessionActorRecordControl08(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    if (self.timed[2].time.current >= self.timed[2].duration)
    {
        self.controlFlags &= ~8u;
        return 1;
    }

    const float offset = self.timed[2].angle * g_AnimationTimeScale;
    self.angle = AddAngles(self.angle, offset);
    const float speed = self.timed[2].magnitude * g_AnimationTimeScale + self.speed;
    self.speed = speed;
    reinterpret_cast<SessionActorRecordPolarPair *>(&self.velocity)->SetPolar(self.angle, speed);
    AdvanceStageTimer(&self.timed[2].time);
    return 0;
}
