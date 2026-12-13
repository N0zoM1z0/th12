#include "LaserLineInitialization.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryGraze.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;
SecondaryActorReferencesView *g_SecondaryActorReferences;

namespace
{
int decodeCalls, completedCalls, rectangleCalls, contactCalls, grazeCalls, vmCalls;
int contactResult;
unsigned int calls[16];
int callCount;
CameraVector contactPoint;
float contactAngle, contactWidth, contactLength;
AnimationVmView *vms[2];
SecondaryReferenceStateView reference;
AnimationSpriteView sprite;

unsigned int &Flags(LaserLineInf &laser)
{ return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&laser) + 0x430); }
float &FloatAt(LaserLineInf &laser, unsigned int offset)
{ return *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(&laser) + offset); }
StageTimerView &Wait(LaserLineInf &laser)
{ return *reinterpret_cast<StageTimerView *>(reinterpret_cast<unsigned char *>(&laser) + 0x188); }
LaserLineInitialDataView &Settings(LaserLineInf &laser)
{ return *reinterpret_cast<LaserLineInitialDataView *>(&laser.extension); }

// Compiler-generated test vtable observes the actual virtual slot order.
struct Fixture
{
    LaserLineInf &Line() { return *reinterpret_cast<LaserLineInf *>(this); }
    virtual void Commands() { ++decodeCalls; }
    virtual int Init(const void *) { assert(false); return 0; }
    virtual int Update() { assert(false); return 0; }
    virtual int Draw() { assert(false); return 0; }
    virtual int Unlink() { assert(false); return 0; }
    virtual int Transition(int, int) { assert(false); return 0; }
    virtual int Rectangle(const CameraVector *center, const CameraVector *size, unsigned int flags, int protection)
    {
        assert(center == &reference.position && size->x == 32 && size->y == 32 && size->z == 0);
        assert(flags == 0 && protection == 1);
        ++rectangleCalls;
        return 0;
    }
    virtual int Circle(const CameraVector *, float, unsigned int, int) { assert(false); return 0; }
    virtual int Slot20(unsigned int, unsigned int, unsigned int, unsigned int) { assert(false); return 0; }
    virtual int Slot24(const CameraVector *, float) { assert(false); return 0; }
    int Record(unsigned int flag)
    {
        calls[callCount++] = flag;
        Flags(Line()) &= ~flag;
        ++completedCalls;
        return 1;
    }
    virtual int Slot28() { return Record(1); }
    virtual int Slot2c() { return Record(4); }
    virtual int Slot30() { return Record(8); }
    virtual int Slot34() { return Record(0x10); }
    virtual int Slot38() { return Record(0x40); }
    virtual int Slot3c() { return Record(0x20); }
    virtual int Slot40() { return Record(0x100); }
    virtual int Slot44() { return Record(0x20000); }
    virtual int Slot48() { return Record(0x40000); }
    virtual int Slot4c() { return Record(0x800000); }
    unsigned char storage[sizeof(LaserLineInf) - sizeof(void *)];
};
typedef char FixtureSize[(sizeof(Fixture) == sizeof(LaserLineInf)) ? 1 : -1];
void ClearObservers()
{
    decodeCalls = completedCalls = rectangleCalls = contactCalls = grazeCalls = vmCalls = callCount = 0;
    contactResult = 0;
}
void Reset(Fixture &fixture)
{
    memset(fixture.storage, 0, sizeof(fixture.storage));
    LaserLineInf &laser = fixture.Line();
    laser.position.x = 10; laser.position.y = 100; laser.position.z = 30;
    laser.length = 20;
    FloatAt(laser, 0x70) = 8;
    FloatAt(laser, 0x74) = 4;
    FloatAt(laser, 0x5c) = 2; FloatAt(laser, 0x60) = 4; FloatAt(laser, 0x64) = 6;
    Settings(laser).value010 = 30;
    laser.firstVm.sprite = &sprite;
    SetStageTimer(&laser.secondTime, 0);
    SetStageTimer(&laser.thirdTime, 0);
    SetStageTimer(&laser.protectionTime, 0);
    SetStageTimer(&Wait(laser), 0);
    g_AnimationTimeScale = 1.0f;
    ClearObservers();
}
void CheckVms(LaserLineInf &laser, int count)
{
    assert(vmCalls == count);
    if (count) assert(vms[0] == reinterpret_cast<AnimationVmView *>(&laser.firstVm));
    if (count == 2) assert(vms[1] == reinterpret_cast<AnimationVmView *>(&laser.secondVm));
}
void Run()
{
    Fixture fixture;
    LaserLineInf &laser = fixture.Line();
    sprite.width = 4; sprite.height = 8;
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&reference);
    Reset(fixture);
    unsigned int expected[] = {1,4,8,0x10,0x40,0x20,0x100,0x20000,0x40000,0x800000};
    for (int i = 0; i < 10; ++i) Flags(laser) |= expected[i];
    Flags(laser) |= 0x1000;
    laser.protection = 3;
    assert(laser.LaserLineInf::Slot08() == 0);
    assert(decodeCalls == 2 && completedCalls == 10 && callCount == 10);
    assert(!memcmp(calls, expected, sizeof(expected)) && Flags(laser) == 0);
    assert(laser.protection == 2 && laser.length == 24 && laser.position.x == 10);
    assert(laser.firstVm.scaleX == 2 && laser.firstVm.scaleY == 3 && (laser.firstVm.flags.value & 8));
    assert(laser.thirdTime.current == 1 && laser.secondTime.current == 0);
    CheckVms(laser, 2);

    Reset(fixture);
    Flags(laser) = 0x1000; laser.protection = 3;
    SetStageTimer(&Wait(laser), 2);
    g_AnimationTimeScale = 0.5f;
    assert(laser.LaserLineInf::Slot08() == 0);
    assert(Wait(laser).previous == 2 && Wait(laser).current == 1 && Wait(laser).fraction == 1.5f);
    assert(laser.protection == 2 && decodeCalls == 1 && Flags(laser) == 0x1000);
    CheckVms(laser, 2);

    Reset(fixture);
    laser.length = 29; Settings(laser).value010 = 30;
    assert(laser.LaserLineInf::Slot08() == 0 && laser.length == 30);
    assert(laser.position.x == 10 && FloatAt(laser, 0x78) == 0);
    ClearObservers();
    Settings(laser).value018 = 32;
    assert(laser.LaserLineInf::Slot08() == 0);
    assert(laser.position.x == 12 && laser.position.y == 104 && laser.position.z == 36);
    assert(FloatAt(laser, 0x78) == 4 && laser.length == 28 && Settings(laser).value010 == 28);
    CheckVms(laser, 1);
    ClearObservers();
    FloatAt(laser, 0x78) = 30;
    assert(laser.LaserLineInf::Slot08() == 1 && laser.length == -2);
    CheckVms(laser, 0);

    Reset(fixture); laser.position.x = 500;
    assert(laser.LaserLineInf::Slot08() == 1);
    CheckVms(laser, 0);
    Reset(fixture); laser.position.x = 500; SetStageTimer(&laser.protectionTime, 1);
    assert(laser.LaserLineInf::Slot08() == 0 && laser.protectionTime.current == 0);
    CheckVms(laser, 2);

    Reset(fixture); contactResult = 1;
    assert(laser.LaserLineInf::Slot08() == 0);
    assert(contactCalls == 1 && rectangleCalls == 1 && grazeCalls == 0);
    assert(contactPoint.x == 12.4f && contactPoint.y == 100 && contactAngle == 0);
    assert(contactWidth == 4 && contactLength == 19.2f && laser.secondTime.current == 0);
    CheckVms(laser, 2);

    Reset(fixture); FloatAt(laser, 0x70) = 40; contactResult = 2;
    assert(laser.LaserLineInf::Slot08() == 0);
    assert(contactWidth == 12 && grazeCalls == 1 && laser.secondTime.current == 1);
    ClearObservers(); contactResult = 2;
    assert(laser.LaserLineInf::Slot08() == 0 && grazeCalls == 0 && laser.secondTime.current == 2);
    CheckVms(laser, 2);
    Reset(fixture); FloatAt(laser, 0x70) = 3;
    assert(laser.LaserLineInf::Slot08() == 0 && !contactCalls);
    CheckVms(laser, 2);
}
}
int __stdcall ClassifyRotatedSecondaryContact(const CameraVector *at, float angle, float width, float length)
{
    ++contactCalls; contactPoint = *at; contactAngle = angle; contactWidth = width; contactLength = length;
    return contactResult;
}
void __stdcall RegisterSecondaryGraze(const CameraVector *position)
{ assert(position == &reference.position); ++grazeCalls; }
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{ assert(vmCalls < 2); vms[vmCalls++] = vm; return 0; }
int main() { Run(); return 0; }
