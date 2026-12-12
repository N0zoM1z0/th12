#include "SessionActorRecordTick.hpp"
#include "SessionActorEmissionFields.hpp"
#include <assert.h>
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
    return 0;
}
