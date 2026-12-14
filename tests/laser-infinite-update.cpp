#include "LaserInfiniteControlFields.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryGraze.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <string.h>
#include <math.h>

float g_AnimationTimeScale = 1.0f;
SecondaryMasterView *g_SecondaryMaster;
SecondaryActorReferencesView *g_SecondaryActorReferences;

namespace
{
int contactResult, contactCalls, rectangleCalls, grazeCalls, vmCalls;
CameraVector observedCenter;
float observedAngle, observedWidth, observedLength;
AnimationVmView *observedVm[2];
SecondaryReferenceStateView reference;
AnimationSpriteView sprite;

// A test-only compiler-generated virtual table. The command slot delegates to
// the real owned member; the rectangle slot observes its live arguments.
struct LaserFixture
{
    virtual void Commands()
    {
        reinterpret_cast<LaserInfiniteInf *>(this)->LaserInfiniteInf::Slot00();
    }
    virtual void Init() { assert(false); }
    virtual void Update() { assert(false); }
    virtual void Draw() { assert(false); }
    virtual void Unlink() { assert(false); }
    virtual void Transition() { assert(false); }
    virtual int Rectangle(const CameraVector *center, const CameraVector *size,
        unsigned int flags, int protection)
    {
        assert(center == &reference.position && size->x == 32 && size->y == 32 && size->z == 0);
        assert(flags == 0 && protection == 1);
        ++rectangleCalls;
        return 0;
    }
    unsigned char storage[sizeof(LaserInfiniteInf) - sizeof(void *)];
};
typedef char FixtureSize[sizeof(LaserFixture) == sizeof(LaserInfiniteInf) ? 1 : -1];

float &FloatAt(LaserInfiniteInf &laser, unsigned int offset)
{
    return *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(&laser) + offset);
}
int &IntAt(LaserInfiniteInf &laser, unsigned int offset)
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&laser) + offset);
}
StageTimerView &Wait(LaserInfiniteInf &laser)
{
    return *reinterpret_cast<StageTimerView *>(reinterpret_cast<unsigned char *>(&laser) + 0x188);
}
LaserInfiniteControlFields &Controls(LaserInfiniteInf &laser)
{
    return *reinterpret_cast<LaserInfiniteControlFields *>(&laser);
}
void ResetObservers()
{
    contactResult = contactCalls = rectangleCalls = grazeCalls = vmCalls = 0;
}
void Reset(LaserFixture &fixture)
{
    memset(fixture.storage, 0, sizeof(fixture.storage));
    LaserInfiniteInf &laser = *reinterpret_cast<LaserInfiniteInf *>(&fixture);
    laser.firstVm.sprite = &sprite;
    laser.transitionState = 3;
    laser.position.x = 10;
    laser.position.y = 20;
    laser.position.z = 30;
    laser.length = 20;
    FloatAt(laser, 0x70) = 8;
    FloatAt(laser, 0x74) = 4;
    FloatAt(laser, 0x474) = 30;
    FloatAt(laser, 0x47c) = 24;
    IntAt(laser, 0x484) = 2;
    IntAt(laser, 0x488) = 4;
    IntAt(laser, 0x48c) = 6;
    IntAt(laser, 0x490) = 4;
    SetStageTimer(&laser.firstTime, 0);
    SetStageTimer(&Wait(laser), 0);
    g_AnimationTimeScale = 1.0f;
    ResetObservers();
}
void CheckVms(LaserInfiniteInf &laser, int count)
{
    assert(vmCalls == count);
    if (count > 0) assert(observedVm[0] == reinterpret_cast<AnimationVmView *>(&laser.firstVm));
    if (count > 1) assert(observedVm[1] == reinterpret_cast<AnimationVmView *>(&laser.secondVm));
}
void Run()
{
    LaserFixture fixture;
    LaserInfiniteInf &laser = *reinterpret_cast<LaserInfiniteInf *>(&fixture);
    sprite.width = 4;
    sprite.height = 8;
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&reference);
    SecondaryMasterView master;
    Reset(fixture);
    Controls(laser).controls[0].type = 0x200;
    Controls(laser).controls[0].values[2].integer = 9;
    FloatAt(laser, 0x460) = 2;
    FloatAt(laser, 0x464) = 4;
    FloatAt(laser, 0x468) = 6;
    FloatAt(laser, 0x470) = 0.5f;
    g_AnimationTimeScale = 0.5f;
    assert(laser.LaserInfiniteInf::Slot08() == 0);
    assert(Controls(laser).controlIndex == 1 && laser.protection == 9);
    assert(laser.length == 22 && laser.angle == 0.25f);
    assert(laser.position.x == 11 && laser.position.y == 22 && laser.position.z == 33);
    assert(laser.transitionState == 3 && !contactCalls);
    assert(laser.firstVm.scaleX == 2 && laser.firstVm.scaleY == 2.75f && (laser.firstVm.flags.value & 8));
    CheckVms(laser, 2);

    // Each motion product rounds to a float before the separate position sum.
    // 4097 * 4097 is exactly 16785409, which rounds to 16785408.
    Reset(fixture);
    laser.position.x = -16785408.0f;
    laser.position.y = 16785408.0f;
    laser.position.z = -0.0f;
    FloatAt(laser, 0x460) = 4097.0f;
    FloatAt(laser, 0x464) = -4097.0f;
    FloatAt(laser, 0x468) = -0.0f;
    g_AnimationTimeScale = 4097.0f;
    assert(laser.LaserInfiniteInf::Slot08() == 0);
    assert(laser.position.x == 0.0f && laser.position.y == 0.0f);
    unsigned int zWord;
    memcpy(&zWord, &laser.position.z, sizeof(zWord));
    assert(zWord == 0x80000000u);
    CheckVms(laser, 2);

    Reset(fixture);
    Controls(laser).controlFlags = 0x1000;
    SetStageTimer(&Wait(laser), 1);
    laser.protection = 3;
    FloatAt(laser, 0x78) = 1;
    assert(laser.LaserInfiniteInf::Slot08() == 0);
    assert(Wait(laser).current == 0 && laser.protection == 2 && Controls(laser).controlFlags == 0x1000);
    CheckVms(laser, 1);
    ResetObservers();
    assert(laser.LaserInfiniteInf::Slot08() == 0);
    assert(Controls(laser).controlFlags == 0 && laser.protection == 1);
    ResetObservers();
    assert(laser.LaserInfiniteInf::Slot08() == 0 && laser.protection == 1);

    Reset(fixture);
    unsigned int actorWords[(0x1074 + sizeof(CameraVector)) / sizeof(unsigned int)];
    memset(actorWords, 0, sizeof(actorWords));
    CameraVector *actorPosition = reinterpret_cast<CameraVector *>(reinterpret_cast<unsigned char *>(actorWords) + 0x1074);
    actorPosition->x = 100; actorPosition->y = 200; actorPosition->z = 300;
    master.slot01c = reinterpret_cast<SecondaryActorDeleteView *>(actorWords);
    IntAt(laser, 0x4a8) = 1;
    FloatAt(laser, 0x460) = 2; FloatAt(laser, 0x464) = 3; FloatAt(laser, 0x468) = 4;
    FloatAt(laser, 0x74) = 40;
    assert(laser.LaserInfiniteInf::Slot08() == 0);
    assert(laser.position.x == 102 && laser.position.y == 203 && laser.position.z == 304 && laser.length == 30);
    master.slot01c = NULL;

    Reset(fixture);
    SetStageTimer(&laser.firstTime, 2);
    contactResult = 1;
    assert(laser.LaserInfiniteInf::Slot08() == 0);
    assert(laser.transitionState == 4 && laser.firstTime.current == 0);
    assert(contactCalls == 1 && rectangleCalls == 1 && grazeCalls == 0);
    assert(observedCenter.x == 10 && observedCenter.y == 20 && observedCenter.z == 30);
    assert(observedWidth == 4 && observedLength == 24 && observedAngle == 0);
    ResetObservers();
    SetStageTimer(&laser.firstTime, 2);
    assert(laser.LaserInfiniteInf::Slot08() == 0 && FloatAt(laser, 0x70) == 12);
    ResetObservers();
    SetStageTimer(&laser.firstTime, 4);
    assert(laser.LaserInfiniteInf::Slot08() == 0 && laser.transitionState == 2 && FloatAt(laser, 0x70) == 24);
    assert(laser.firstTime.current == 0);
    ResetObservers();
    FloatAt(laser, 0x70) = 48;
    SetStageTimer(&laser.firstTime, 3);
    contactResult = 2;
    assert(laser.LaserInfiniteInf::Slot08() == 0 && grazeCalls == 1 && rectangleCalls == 0);
    assert(fabs(observedWidth - (48.0f - 64.0f / 3.0f)) < 0.00001f);
    ResetObservers();
    SetStageTimer(&laser.firstTime, 4);
    contactResult = 2;
    assert(laser.LaserInfiniteInf::Slot08() == 0 && grazeCalls == 0 && contactCalls == 1);
    ResetObservers();
    SetStageTimer(&laser.firstTime, 6);
    assert(laser.LaserInfiniteInf::Slot08() == 0 && laser.transitionState == 5 && !contactCalls);
    assert(FloatAt(laser, 0x70) == 24 && laser.firstTime.current == 0);
    ResetObservers();
    SetStageTimer(&laser.firstTime, 2);
    assert(laser.LaserInfiniteInf::Slot08() == 0 && FloatAt(laser, 0x70) == 12);
    ResetObservers();
    SetStageTimer(&laser.firstTime, 4);
    assert(laser.LaserInfiniteInf::Slot08() == 1 && !contactCalls && !vmCalls);

    // At the width boundary the wider formula applies. Preserve the VM's
    // unrelated flags, and accept a negative-zero gate as ordered zero.
    Reset(fixture);
    laser.transitionState = 2;
    FloatAt(laser, 0x70) = 32.0f;
    FloatAt(laser, 0x78) = -0.0f;
    laser.firstVm.flags.value = 0x10000u;
    contactResult = 1;
    assert(laser.LaserInfiniteInf::Slot08() == 0);
    assert(contactCalls == 1 && rectangleCalls == 1 && observedWidth == 16.0f);
    assert(laser.firstVm.flags.value == 0x10008u);
    assert(laser.firstVm.scaleX == 8.0f);
    CheckVms(laser, 2);

    // The contact expression stays wide until the float call argument, and
    // the two scale quotients round only when published to the VM.
    const float widths[] = {-0.0f, 31.999998092651367f, 32.000003814697266f, 33.125f, 100.5f};
    sprite.width = 7.0f;
    sprite.height = 11.0f;
    for (unsigned int i = 0; i < sizeof(widths) / sizeof(widths[0]); ++i)
    {
        Reset(fixture);
        laser.transitionState = 2;
        laser.length = 23.75f;
        FloatAt(laser, 0x474) = 23.75f;
        FloatAt(laser, 0x70) = widths[i];
        laser.firstVm.flags.value = 0x40000001u;
        const float expectedWidth = static_cast<float>(widths[i] < 32.0f ?
            widths[i] * 0.5 : widths[i] - (16.0 + widths[i]) / 3.0);
        const float expectedX = static_cast<float>(static_cast<double>(widths[i]) / sprite.width);
        const float expectedY = static_cast<float>(23.75 / sprite.height);
        assert(laser.LaserInfiniteInf::Slot08() == 0);
        assert(contactCalls == 1 && observedLength == 23.75f);
        assert(!memcmp(&observedWidth, &expectedWidth, sizeof(float)));
        assert(!memcmp(&laser.firstVm.scaleX, &expectedX, sizeof(float)));
        assert(!memcmp(&laser.firstVm.scaleY, &expectedY, sizeof(float)));
        assert(laser.firstVm.flags.value == 0x40000009u);
        CheckVms(laser, 2);
    }
    sprite.width = 4;
    sprite.height = 8;

    Reset(fixture);
    laser.transitionState = 4;
    IntAt(laser, 0x488) = IntAt(laser, 0x48c) = IntAt(laser, 0x490) = 0;
    assert(laser.LaserInfiniteInf::Slot08() == 1 && laser.transitionState == 5 && !vmCalls);
}
}

int __stdcall ClassifyRotatedSecondaryContact(const CameraVector *position, float angle,
    float width, float length)
{
    ++contactCalls;
    observedCenter = *position;
    observedAngle = angle; observedWidth = width; observedLength = length;
    return contactResult;
}
void __stdcall RegisterSecondaryGraze(const CameraVector *position)
{
    assert(position == &reference.position);
    ++grazeCalls;
}
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    assert(vmCalls < 2);
    observedVm[vmCalls++] = vm;
    return 0;
}
int main() { Run(); return 0; }
