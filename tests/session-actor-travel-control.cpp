#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;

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
    return 0;
}
