#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SecondaryReferenceState.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];

namespace
{
union RecordStorage
{
    unsigned int alignment;
    unsigned char bytes[sizeof(SessionActorFileRecordView)];
};

int Run(float x, float y, float angle, int mode, int duration, int expected)
{
    RecordStorage storage;
    memset(storage.bytes, 0, sizeof(storage.bytes));
    AnimationSpriteView sprite;
    memset(&sprite, 0, sizeof(sprite));
    sprite.width = 16.0f;
    sprite.height = 20.0f;
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(storage.bytes);
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    self.position.x = x;
    self.position.y = y;
    self.angle = angle;
    self.controlFlags = 0x420;
    self.vm.sprite = mode ? &sprite : 0;
    SessionActorTimedControl &control = self.timed[12];
    control.duration = mode;
    control.time.scale = &g_AnimationTimeScale;
    control.time.current = duration;
    control.time.fraction = static_cast<float>(duration);
    const int done = StepSessionActorRecordControl400(record);
    assert(done == expected);
    assert(control.time.previous == duration && control.time.current == duration - 1);
    assert(self.controlFlags == (done ? 0x20u : 0x420u));
    assert(self.position.x == x && self.position.y == y);
    return done;
}

void CheckPositionTween()
{
    RecordStorage storage;
    memset(storage.bytes, 0, sizeof(storage.bytes));
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(storage.bytes);
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    SessionActorTimedControl &control = self.timed[9];
    const CameraVector start = {4.0f, 6.0f, 9.0f};
    const CameraVector end = {10.0f, 2.0f, 1.0f};
    self.position = start;
    self.speed = 11.0f;
    self.angle = 1.0f;
    self.controlFlags = 0x2000400u;
    self.positionTween.initial = start;
    self.positionTween.target = end;
    self.positionTween.duration = 2;
    self.positionTween.time.scale = &g_AnimationTimeScale;
    control.time.scale = &g_AnimationTimeScale;
    control.duration = 2;
    control.vector = end;
    control.magnitude = 2.5f;

    assert(StepSessionActorRecordControl2000000(record) == 0);
    assert(self.position.x == start.x && self.position.y == start.y && self.position.z == start.z);
    assert(self.velocity.x == 3.0f && self.velocity.y == -2.0f && self.velocity.z == 0.0f);
    assert(fabs(self.angle - atan2(-2.0, 3.0)) < 0.00001);
    assert(control.time.previous == 0 && control.time.current == 1 && control.time.fraction == 1.0f);
    assert(self.controlFlags == 0x2000400u);

    // Use the XY step as the tick's motion pass would at scale 1.
    self.position.x += self.velocity.x;
    self.position.y += self.velocity.y;
    assert(StepSessionActorRecordControl2000000(record) == 0);
    assert(self.positionTween.duration == 0 && control.time.current == 2);
    assert(self.velocity.x == 3.0f && self.velocity.y == -2.0f && self.velocity.z == 0.0f);

    const float angle = self.angle;
    self.positionTween.target.x = -999.0f; // Completion uses the control's snapshot.
    assert(StepSessionActorRecordControl2000000(record) == 1);
    assert(self.controlFlags == 0x400u && control.time.current == 2);
    assert(self.position.x == end.x && self.position.y == end.y && self.position.z == end.z);
    assert(self.speed == 2.5f && self.angle == angle && self.velocity.z == 0.0f);
    assert(fabs(self.velocity.x - cos(angle) * 2.5) < 0.00001);
    assert(fabs(self.velocity.y - sin(angle) * 2.5) < 0.00001);
}

void CheckAccelerationControls()
{
    RecordStorage storage;
    memset(storage.bytes, 0, sizeof(storage.bytes));
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(storage.bytes);
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    g_AnimationTimeScale = 0.5f;
    self.controlFlags = 0x21u;
    self.speed = 2.0f;
    self.velocity.z = -3.0f;
    SessionActorTimedControl &boost = self.timed[0];
    boost.time.scale = &g_AnimationTimeScale;
    boost.time.current = 15;
    boost.time.fraction = 15.5f;
    assert(StepSessionActorRecordControl01(record) == 0);
    assert(self.velocity.x == 2.15625f && self.velocity.y == 0.0f && self.velocity.z == -3.0f);
    assert(self.speed == 2.0f && boost.time.current == 16 && self.controlFlags == 0x21u);
    assert(StepSessionActorRecordControl01(record) == 0);
    assert(self.velocity.x == 2.0f && boost.time.fraction == 16.5f);
    assert(StepSessionActorRecordControl01(record) == 0);
    assert(self.velocity.x == 1.84375f && boost.time.current == 17);
    assert(StepSessionActorRecordControl01(record) == 1);
    assert(self.controlFlags == 0x20u && boost.time.fraction == 17.0f && self.velocity.x == 1.84375f);

    self.angle = 3.0f;
    self.controlFlags |= 8u;
    SessionActorTimedControl &angular = self.timed[2];
    angular.time.scale = &g_AnimationTimeScale;
    angular.angle = 0.5f;
    angular.magnitude = -2.0f;
    angular.duration = 1;
    assert(StepSessionActorRecordControl08(record) == 0);
    assert(fabs(self.angle - (3.25 - 6.2831853)) < 0.00001 && self.speed == 1.0f);
    assert(fabs(self.velocity.x - cos(self.angle)) < 0.00001);
    assert(fabs(self.velocity.y - sin(self.angle)) < 0.00001 && self.velocity.z == -3.0f);
    assert(angular.time.fraction == 0.5f && angular.time.current == 0 && self.controlFlags == 0x28u);
    assert(StepSessionActorRecordControl08(record) == 0);
    assert(self.speed == 0.0f && angular.time.current == 1);
    const float angle = self.angle;
    assert(StepSessionActorRecordControl08(record) == 1);
    assert(self.angle == angle && self.controlFlags == 0x20u && angular.time.fraction == 1.0f);
    g_AnimationTimeScale = 1.0f;
}

void CheckHomingAndTranslation()
{
    RecordStorage storage;
    memset(storage.bytes, 0, sizeof(storage.bytes));
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(storage.bytes);
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    SecondaryReferenceStateView reference;
    memset(&reference, 0, sizeof(reference));
    reference.position.x = 10.0f;
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&reference);
    g_AnimationTimeScale = 0.5f;
    self.speed = 4.0f;
    self.velocity.z = 7.0f;
    self.controlFlags = 0x800020u;
    SessionActorTimedControl &homing = self.timed[8];
    homing.angle = 1.0f;
    homing.magnitude = 0.5f;
    homing.duration = 1;
    homing.time.scale = &g_AnimationTimeScale;
    assert(StepSessionActorRecordControl800000(record) == 0);
    assert(self.angle == 0.25f && self.speed == 4.0f && self.velocity.z == 7.0f);
    assert(fabs(self.velocity.x - 4.0 * cos(0.25)) < 0.00001);
    assert(fabs(self.velocity.y - 4.0 * sin(0.25)) < 0.00001);
    assert(homing.time.current == 0 && homing.time.fraction == 0.5f);
    reference.position.x = 0.0f;
    reference.position.y = 10.0f;
    assert(StepSessionActorRecordControl800000(record) == 0);
    assert(fabs(self.angle - (0.25 + (1.57079637 + 1.0 - 0.25) * 0.25)) < 0.00001);
    const float angle = self.angle;
    assert(StepSessionActorRecordControl800000(record) == 1);
    assert(self.controlFlags == 0x20u && self.angle == angle && homing.time.current == 1);
    g_SecondaryActorReferences = 0;

    self.controlFlags = 0x800002au;
    self.position.x = 1.0f;
    const CameraVector increment = {4.0f, -2.0f, 8.0f};
    SessionActorTimedControl &translation = self.timed[10];
    translation.vector = increment;
    translation.duration = 2;
    translation.time.current = 1;
    translation.time.fraction = 1.5f;
    assert(StepSessionActorRecordControl8000000(record) == 0);
    assert(self.position.x == 3.0f && self.position.y == -1.0f && self.position.z == 4.0f);
    assert(translation.time.previous == -1 && translation.time.current == 0 && translation.time.fraction == 0.0f);
    assert(translation.time.scale == &g_AnimationTimeScale && (translation.time.flags & 1));
    assert(StepSessionActorRecordControl8000000(record) == 0);
    assert(self.position.x == 5.0f && self.position.y == -2.0f && self.position.z == 8.0f);
    translation.time.current = 2;
    assert(StepSessionActorRecordControl8000000(record) == 1);
    assert(self.controlFlags == 0x8000020u && translation.time.current == 2);
    assert(self.position.x == 5.0f && self.position.y == -2.0f && self.position.z == 8.0f);
    g_AnimationTimeScale = 1.0f;
}

void CheckWrapControl(bool vertical)
{
    int (*step)(SessionActorFileRecordView *) = vertical
        ? StepSessionActorRecordControl40000 : StepSessionActorRecordControl20000;
    const unsigned int flag = vertical ? 0x40000u : 0x20000u;
    RecordStorage storage;
    memset(storage.bytes, 0, sizeof(storage.bytes));
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(storage.bytes);
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    AnimationSpriteView sprite;
    memset(&sprite, 0, sizeof(sprite));
    sprite.width = 16.0f;
    sprite.height = 20.0f;
    self.vm.sprite = &sprite;
    self.controlFlags = flag | 0x20u;
    self.position.x = 0.0f;
    self.position.y = 224.0f;
    self.position.z = 9.0f;
    float &axis = vertical ? self.position.y : self.position.x;
    float &other = vertical ? self.position.x : self.position.y;
    const float halfOverlap = vertical ? -5.0f : -196.0f;
    const float low = vertical ? -14.0f : -205.0f;
    const float high = vertical ? 462.0f : 205.0f;
    const float span = vertical ? 468.0f : 400.0f;
    SessionActorTimedControl &wrap = self.timed[vertical ? 7 : 6];
    wrap.time.scale = &g_AnimationTimeScale;
    wrap.time.current = 1;
    wrap.time.fraction = 1.0f;
    g_AnimationTimeScale = 0.5f;
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    for (int i = 0; i < 12; ++i) g_SoundManagerQueue.effects.ids[i] = -1;
    self.followupSound = 2;
    axis = halfOverlap;
    assert(step(record) == 0 && axis == halfOverlap && wrap.time.fraction == 1.0f);
    assert(g_SoundManagerQueue.effects.ids[0] == -1);
    axis = low;
    assert(step(record) == 1 && axis == low + span && self.position.z == 9.0f);
    assert(wrap.time.previous == 1 && wrap.time.current == 0 && wrap.time.fraction == 0.5f);
    assert(self.controlFlags == 0x20u && g_SoundManagerQueue.effects.ids[0] == 2);

    self.controlFlags |= flag;
    self.followupSound = -1;
    g_SoundManagerQueue.effects.ids[0] = -1;
    wrap.time.current = 2;
    wrap.time.fraction = 2.0f;
    axis = high;
    assert(step(record) == 0 && axis == high - span && wrap.time.fraction == 1.5f);
    assert(self.controlFlags == (flag | 0x20u) && g_SoundManagerQueue.effects.ids[0] == -1);

    // An outside sprite on the other axis still takes the expiry check,
    // but with no wrap on this axis there is no timer decrement or sound.
    axis = vertical ? 224.0f : 0.0f;
    other = vertical ? 300.0f : 500.0f;
    wrap.time.current = 0;
    wrap.time.fraction = 0.0f;
    assert(step(record) == 1 && axis == (vertical ? 224.0f : 0.0f));
    assert(self.controlFlags == 0x20u && wrap.time.fraction == 0.0f);
    g_AnimationTimeScale = 1.0f;
}

void CheckVelocityControl(unsigned int flag)
{
    int (*step)(SessionActorFileRecordView *) = flag == 4
        ? StepSessionActorRecordControl04 : StepSessionActorRecordControl20000000;
    RecordStorage storage;
    memset(storage.bytes, 0, sizeof(storage.bytes));
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(storage.bytes);
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    SessionActorTimedControl &control = self.timed[flag == 4 ? 1 : 11];
    const CameraVector velocity = {3.0f,4.0f,5.0f}, increment = {2.0f,-10.0f,4.0f};
    self.controlFlags = (flag | 0x20u);
    self.velocity = velocity;
    self.speed = 4.0f;
    control.vector = increment;
    control.magnitude = 2.0f;
    control.duration = 1;
    control.time.scale = &g_AnimationTimeScale;
    g_AnimationTimeScale = 0.5f;
    assert(step(record) == 0);
    assert(self.speed == 5.0f && self.velocity.x == 4.0f && self.velocity.y == -1.0f && self.velocity.z == 7.0f);
    assert(fabs(self.angle - atan2(-1.0,4.0)) < 0.00001);
    assert(control.time.current == 0 && control.time.fraction == 0.5f && self.controlFlags == (flag | 0x20u));
    assert(step(record) == 0);
    assert(self.speed == 6.0f && self.velocity.x == 5.0f && self.velocity.y == -6.0f && self.velocity.z == 9.0f);
    assert(control.time.current == 1 && control.time.fraction == 1.0f);
    const float angle = self.angle;
    assert(step(record) == 1);
    assert(self.controlFlags == 0x20u && self.speed == 6.0f && self.angle == angle);
    assert(self.velocity.x == 5.0f && self.velocity.y == -6.0f && self.velocity.z == 9.0f);
    assert(control.time.current == 1 && control.time.fraction == 1.0f);

    self.controlFlags |= flag;
    self.velocity.x = 0.0001f; self.velocity.y = -0.0001f;
    control.vector.x = control.vector.y = control.vector.z = 0.0f;
    control.time.current = 0;
    assert(step(record) == 0);
    assert(self.angle == angle); // Ordered strict threshold, not a closed bound.
    g_AnimationTimeScale = 1.0f;
}

void CheckRetargetControl(unsigned int flag)
{
    int (*step)(SessionActorFileRecordView *) = flag == 0x20
        ? StepSessionActorRecordControl20 : flag == 0x40
        ? StepSessionActorRecordControl40 : StepSessionActorRecordControl10;
    const unsigned int activeFlags = 0x400u | flag;
    RecordStorage storage;
    memset(storage.bytes, 0, sizeof(storage.bytes));
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(storage.bytes);
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    SessionActorTimedControl &control = self.timed[3];
    static SecondaryReferenceStateView reference;
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&reference);
    reference.position.x = 10.0f;
    reference.position.y = 0.0f;
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    for (int i = 0; i < 12; ++i) g_SoundManagerQueue.effects.ids[i] = -1;
    SoundEffectRuntimeView *effects = reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
    g_SoundEffectEnqueueDescriptors[3].enqueueValue = 17;
    self.controlFlags = activeFlags;
    self.followupSound = 3;
    self.speed = 8.0f;
    self.velocity.z = 7.0f;
    control.magnitude = 3.0f;
    control.angle = 1.57079637f;
    control.duration = 4;
    control.limit = 2;
    float scale = 0.5f;
    control.time.scale = &scale;
    control.time.flags = 0x81;
    control.time.current = 2;
    control.time.fraction = 2.5f;

    assert(step(record) == 0);
    assert(self.velocity.x == 3.0f && self.velocity.y == 0.0f && self.velocity.z == 7.0f);
    assert(self.speed == 8.0f && control.count == 0 && control.time.current == 3);
    assert(g_SoundManagerQueue.effects.ids[0] < 0);

    control.time.current = 4;
    control.time.fraction = 4.0f;
    assert(step(record) == 0);
    assert(self.controlFlags == activeFlags && control.count == 1);
    assert(self.speed == 3.0f && self.angle == control.angle && self.velocity.z == 7.0f);
    assert(fabs(self.velocity.x) < 0.00001 && fabs(self.velocity.y - 3.0f) < 0.00001);
    assert(control.time.previous == 0 && control.time.current == 0 && control.time.fraction == 0.5f);
    assert(control.time.scale == &scale && control.time.flags == 0x81);
    assert(g_SoundManagerQueue.effects.ids[0] == 3 && g_SoundManagerQueue.effects.counts[0] == 1);
    assert(effects[3].unknown004 == 17);

    reference.position.x = 0.0f;
    reference.position.y = -10.0f;
    self.followupSound = -1;
    control.time.current = 4;
    control.time.flags &= ~1u;
    if (flag == 0x10) self.angle = 3.0f;
    assert(step(record) == 1);
    assert(self.controlFlags == 0x400u && control.count == 2 && self.speed == 3.0f);
    if (flag == 0x20)
    {
        assert(self.angle == 0.0f && self.velocity.x == 3.0f && self.velocity.y == 0.0f);
    }
    else
    {
        const float angle = flag == 0x40 ? control.angle : 3.0f + control.angle;
        assert(self.angle == angle);
        assert(fabs(self.velocity.x - cos(angle) * 3.0) < 0.00001);
        assert(fabs(self.velocity.y - sin(angle) * 3.0) < 0.00001);
    }
    assert(self.velocity.z == 7.0f);
    assert(control.time.previous == -1 && control.time.current == 0 && control.time.fraction == 0.0f);
    assert(control.time.scale == &g_AnimationTimeScale && control.time.flags == 0x81);
    assert(g_SoundManagerQueue.effects.counts[0] == 1);
    g_SecondaryActorReferences = 0;
}

void CheckPositionHeading(float dx, float dy, float expectedAngle)
{
    RecordStorage storage;
    memset(storage.bytes, 0, sizeof(storage.bytes));
    SessionActorFileRecordView *record = reinterpret_cast<SessionActorFileRecordView *>(storage.bytes);
    SessionActorRecordEmissionFields &self = EmissionFields(record);
    self.angle = 1.0f;
    self.controlFlags = 0x2000000u;
    self.timed[9].duration = 1;
    self.positionTween.target.x = dx;
    self.positionTween.target.y = dy;
    self.positionTween.target.z = 3.0f;
    self.positionTween.duration = 1;
    self.positionTween.time.scale = &g_AnimationTimeScale;
    self.timed[9].time.scale = &g_AnimationTimeScale;
    assert(StepSessionActorRecordControl2000000(record) == 0);
    assert(self.velocity.x == dx && self.velocity.y == dy && self.velocity.z == 0.0f);
    assert(fabs(self.angle - expectedAngle) < 0.00001);
}
}

int main()
{
    Run(0.0f, 224.0f, 0.0f, 0, 5, 0); // Countdown only; no sprite input.
    Run(0.0f, 224.0f, 0.0f, 0, 1, 1);
    Run(-196.0f, 224.0f, 3.1415927f, 1, 5, 0); // The sprite still overlaps the field.
    Run(-300.0f, 224.0f, 0.0f, 1, 5, 0);
    Run(-300.0f, 224.0f, 3.1415927f, 1, 5, 1);
    Run(-300.0f, 224.0f, 0.0f, 1, 1, 1); // An intersecting heading does not stop expiry.
    Run(-300.0f, -100.0f, 0.0f, 1, 5, 1); // Forward corners on only one side.
    Run(-300.0f, -10.0f, 0.0f, 1, 5, 0); // The top corners qualify on both sides.
    Run(-300.0f, -100.0f, 0.78539816f, 1, 5, 0);
    Run(0.0f, 600.0f, -1.57079637f, 1, 5, 0);
    Run(0.0f, 600.0f, 1.57079637f, 1, 5, 1);
    CheckPositionTween();
    CheckPositionHeading(0.0001f, -0.0001f, 1.0f); // Ordered, strict threshold.
    CheckPositionHeading(0.0f, -0.0002f, -1.57079637f);
    CheckVelocityControl(0x4);
    CheckVelocityControl(0x20000000);
    CheckAccelerationControls();
    CheckHomingAndTranslation();
    CheckWrapControl(false);
    CheckWrapControl(true);
    CheckRetargetControl(0x10);
    CheckRetargetControl(0x20);
    CheckRetargetControl(0x40);
    return 0;
}
