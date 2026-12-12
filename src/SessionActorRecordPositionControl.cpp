#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include <math.h>

namespace
{
typedef char PositionControlLayout[(
    offsetof(SessionActorRecordEmissionFields, timed) + 9 * sizeof(SessionActorTimedControl) == 0x8d4 &&
    offsetof(SessionActorTimedControl, magnitude) == 0x14 &&
    offsetof(SessionActorTimedControl, vector) == 0x1c &&
    offsetof(SessionActorTimedControl, duration) == 0x28 &&
    offsetof(SessionActorRecordEmissionFields, velocity) == 0x4c8 &&
    offsetof(SessionActorRecordEmissionFields, angle) == 0x4d8) ? 1 : -1];
}

int StepSessionActorRecordControl2000000(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    if (self.timed[9].time.current >= self.timed[9].duration)
    {
        const float speed = self.timed[9].magnitude;
        const CameraVector target = self.timed[9].vector;
        self.controlFlags &= ~0x2000000u;
        self.speed = speed;
        self.position = target;
        reinterpret_cast<SessionActorRecordPolarPair *>(&self.velocity)->SetPolar(self.angle, speed);
        self.velocity.z = 0.0f;
        return 1;
    }

    const CameraVector previous = self.position;
    const CameraVector &target = StepStageVectorTween(&self.positionTween);
    const CameraVector step = {target.x - previous.x, target.y - previous.y, target.z - previous.z};
    self.velocity = step;
    const double epsilon = static_cast<double>(0.0001f);
    if (static_cast<float>(fabs(static_cast<double>(self.velocity.x))) > epsilon ||
        static_cast<float>(fabs(static_cast<double>(self.velocity.y))) > epsilon)
    {
        float angle = static_cast<float>(atan2(static_cast<double>(self.velocity.y),
            static_cast<double>(self.velocity.x)));
        self.angle = angle;
    }
    self.velocity.z = 0.0f;
    AdvanceStageTimer(&self.timed[9].time);
    return 0;
}
