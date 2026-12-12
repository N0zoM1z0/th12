#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include <math.h>

namespace
{
typedef char VelocityControlLayout[(
    offsetof(SessionActorRecordEmissionFields, timed) + sizeof(SessionActorTimedControl) == 0x734 &&
    offsetof(SessionActorRecordEmissionFields, timed) + 11 * sizeof(SessionActorTimedControl) == 0x93c &&
    offsetof(SessionActorTimedControl, magnitude) == 0x14 &&
    offsetof(SessionActorTimedControl, vector) == 0x1c &&
    offsetof(SessionActorTimedControl, duration) == 0x28) ? 1 : -1];

template<int slot, unsigned int flag>
__forceinline int StepVelocityIncrement(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    if (self.timed[slot].time.current >= self.timed[slot].duration)
    {
        self.controlFlags &= ~flag;
        return 1;
    }

    self.speed = self.timed[slot].magnitude * g_AnimationTimeScale + self.speed;
    CameraVector step;
    step.x = self.timed[slot].vector.x * g_AnimationTimeScale;
    step.y = self.timed[slot].vector.y * g_AnimationTimeScale;
    step.z = self.timed[slot].vector.z * g_AnimationTimeScale;
    self.velocity.x = self.velocity.x + step.x;
    self.velocity.y = self.velocity.y + step.y;
    self.velocity.z = step.z + self.velocity.z;
    const double epsilon = static_cast<double>(0.0001f);
    if (static_cast<float>(fabs(static_cast<double>(self.velocity.x))) > epsilon ||
        static_cast<float>(fabs(static_cast<double>(self.velocity.y))) > epsilon)
    {
        const float angle = static_cast<float>(atan2(static_cast<double>(self.velocity.y),
            static_cast<double>(self.velocity.x)));
        self.angle = angle;
    }
    AdvanceStageTimer(&self.timed[slot].time);
    return 0;
}
}

int StepSessionActorRecordControl04(SessionActorFileRecordView *record)
{
    return StepVelocityIncrement<1, 4>(record);
}

int StepSessionActorRecordControl20000000(SessionActorFileRecordView *record)
{
    return StepVelocityIncrement<11, 0x20000000u>(record);
}
