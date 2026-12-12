#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include "AngleDifferenceCopies.hpp"
#include "AngleMath.hpp"
#include "SecondaryActorGeometry.hpp"

namespace
{
typedef char HomingControlLayout[(
    offsetof(SessionActorRecordEmissionFields, timed) + 8 * sizeof(SessionActorTimedControl) == 0x8a0 &&
    offsetof(SessionActorRecordEmissionFields, timed) + 10 * sizeof(SessionActorTimedControl) == 0x908 &&
    offsetof(SessionActorTimedControl, vector) == 0x1c &&
    offsetof(SessionActorTimedControl, duration) == 0x28) ? 1 : -1];
}

int StepSessionActorRecordControl800000(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    if (self.timed[8].time.current >= self.timed[8].duration)
    {
        self.controlFlags &= ~0x800000u;
        return 1;
    }

    const float step = SessionActorRecordAngleDifference(
        AddAngles(self.timed[8].angle, SecondaryActorReferenceAngle(&self.position)), self.angle)
        * self.timed[8].magnitude * g_AnimationTimeScale;
    const float angle = AddAngles(self.angle, step);
    self.angle = angle;
    reinterpret_cast<SessionActorRecordPolarPair *>(&self.velocity)->SetPolar(angle, self.speed);
    AdvanceStageTimer(&self.timed[8].time);
    return 0;
}

int StepSessionActorRecordControl8000000(SessionActorFileRecordView *record)
{
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    SessionActorTimedControl &control = self.timed[10];
    if (control.time.current >= control.duration)
    {
        // The completion mask clears bits 02h and 08h, not this control.
        self.controlFlags &= ~0xau;
        return 1;
    }

    CameraVector step;
    step.x = control.vector.x * g_AnimationTimeScale;
    step.y = control.vector.y * g_AnimationTimeScale;
    step.z = control.vector.z * g_AnimationTimeScale;
    CameraVector &position = self.position;
    position.x = position.x + step.x;
    position.y = position.y + step.y;
    position.z = position.z + step.z;
    control.time.SetFrame(-1);
    return 0;
}
