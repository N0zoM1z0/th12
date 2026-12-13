#include "LaserDataConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;
namespace
{
struct Fields
{
    unsigned char prefix[0x5c];
    CameraVector velocity;
    float angle;
    unsigned char unknown06c[8];
    float speed;
    unsigned char unknown078[0xc];
    SessionActorTimedControl controls[17];
    unsigned char unknown3f8[0x38];
    unsigned int flags;
};
typedef char Layout[(offsetof(Fields, controls) == 0x84 &&
    offsetof(Fields, flags) == 0x430) ? 1 : -1];
Fields *active;
int soundCalls, lastSound;
bool replaceSettings;
float separateScale;

bool Near(float a, float b) { return fabs(a - b) < 0.00001f; }
template<class Laser> void Check(unsigned int soundOffset)
{
    union Storage { double alignment; unsigned char bytes[sizeof(Laser)]; } storage;
    memset(&storage, 0, sizeof(storage));
    Laser &laser = *reinterpret_cast<Laser *>(storage.bytes);
    Fields &fields = *reinterpret_cast<Fields *>(&laser);
    active = &fields;
    SessionActorTimedControl &control = fields.controls[3];
    int &sound = *reinterpret_cast<int *>(storage.bytes + soundOffset);
    *reinterpret_cast<int *>(storage.bytes + (soundOffset == 0x638 ? 0x630 : 0x638)) = 99;
    sound = 17;
    fields.flags = 0x810;
    fields.speed = 8;
    fields.velocity.z = 123;
    control.duration = 4;
    control.limit = 2;
    control.magnitude = 12;
    control.angle = 0.5f;
    g_AnimationTimeScale = 0.5f;
    SetStageTimer(&control.time, 2);
    soundCalls = 0; replaceSettings = false;
    assert(laser.Laser::Slot34() == 0);
    assert(Near(fields.velocity.x, 4) && Near(fields.velocity.y, 0));
    assert(fields.velocity.z == 123 && fields.speed == 8 && fields.angle == 0);
    assert(control.time.previous == 2 && control.time.current == 2 && control.time.fraction == 2.5f);
    assert(control.count == 0 && fields.flags == 0x810 && soundCalls == 0);

    // The restart sound runs before the live angle/magnitude reads and timer reset.
    replaceSettings = true;
    control.time.current = 4; control.time.fraction = 4.0f;
    control.time.flags = 0x80;
    assert(laser.Laser::Slot34() == 0);
    assert(soundCalls == 1 && lastSound == 17 && control.count == 1);
    assert(fields.speed == 10 && fields.angle == 0.25f);
    assert(Near(fields.velocity.x, 10 * cosf(0.25f)) && Near(fields.velocity.y, 10 * sinf(0.25f)));
    assert(fields.velocity.z == 123 && fields.flags == 0x810);
    assert(control.time.flags == 0x81 && control.time.scale == &g_AnimationTimeScale);
    assert(control.time.previous == 0 && control.time.current == 0 && control.time.fraction == 0.5f);

    // Completion still resets time and publishes velocity, but does not advance.
    sound = -1; replaceSettings = false;
    separateScale = 1.0f;
    control.time.scale = &separateScale; control.time.current = 4; control.time.fraction = 4;
    control.magnitude = 6; control.angle = -0.25f;
    assert(laser.Laser::Slot34() == 1);
    assert(soundCalls == 1 && control.count == 2 && fields.flags == 0x800);
    assert(fields.speed == 6 && fields.angle == 0 && Near(fields.velocity.x, 6) && Near(fields.velocity.y, 0));
    assert(fields.velocity.z == 123);
    assert(control.time.current == 0 && control.time.previous == -1 && control.time.fraction == 0);
    assert(control.time.scale == &separateScale && control.time.flags == 0x81);
}
}
void __stdcall QueueMenuSound(int sound)
{
    ++soundCalls; lastSound = sound;
    assert(active->controls[3].count == 0 && active->speed == 8 && active->angle == 0);
    if (replaceSettings)
    {
        active->controls[3].angle = 0.25f;
        active->controls[3].magnitude = 10;
    }
}
int main()
{
    Check<LaserLineInf>(0x638);
    Check<LaserCurveInf>(0x630);
    return 0;
}
