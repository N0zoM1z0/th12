#include "LaserCurveNodeFields.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryGraze.hpp"
#include <assert.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;
SecondaryActorReferencesView *g_SecondaryActorReferences;
namespace
{
int decodeCalls, controlCalls, rectangleCalls, contactCalls, grazeCalls, vmCalls;
unsigned int seenControls[16];
int contactResult;
bool finishControls, truncateOnContact;
SecondaryReferenceStateView reference;
LaserCurveNodeView history[4];
CameraVector contactPoints[8];
float contactWidths[8], contactLengths[8];
AnimationVmView *lastVm;

unsigned int &Flags(LaserCurveInf &laser)
{ return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&laser) + 0x430); }
float &FloatAt(LaserCurveInf &laser, unsigned int offset)
{ return *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(&laser) + offset); }
StageTimerView &Wait(LaserCurveInf &laser)
{ return *reinterpret_cast<StageTimerView *>(reinterpret_cast<unsigned char *>(&laser) + 0x188); }
LaserCurveGeometryFields &Geometry(LaserCurveInf &laser)
{ return *reinterpret_cast<LaserCurveGeometryFields *>(&laser); }
void Timer(StageTimerView &timer, int current)
{
    timer.previous = -1; timer.current = current; timer.fraction = static_cast<float>(current);
    timer.scale = &g_AnimationTimeScale; timer.flags = 1;
}
// Test-only compiler-generated virtual table to observe the real worker's slots.
struct Fixture
{
    LaserCurveInf &Curve() { return *reinterpret_cast<LaserCurveInf *>(this); }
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
        if (truncateOnContact) Geometry(Curve()).nodeCount = 2;
        return 0;
    }
    virtual int Circle(const CameraVector *, float, unsigned int, int) { assert(false); return 0; }
    virtual int Slot20(unsigned int, unsigned int, unsigned int, unsigned int) { assert(false); return 0; }
    virtual int Slot24(const CameraVector *, float) { assert(false); return 0; }
    int Record(unsigned int flag)
    {
        assert(controlCalls < 16);
        seenControls[controlCalls++] = flag;
        if (!finishControls) return 0;
        Flags(Curve()) &= ~flag;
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
    virtual int Slot50() { return Record(0x400); }
    unsigned char storage[sizeof(LaserCurveInf) - sizeof(void *)];
};
typedef char FixtureSize[(sizeof(Fixture) == sizeof(LaserCurveInf)) ? 1 : -1];
void Reset(Fixture &fixture)
{
    memset(fixture.storage, 0, sizeof(fixture.storage));
    LaserCurveInf &curve = fixture.Curve();
    curve.nodes = reinterpret_cast<SessionTransitionNodeView *>(history);
    Geometry(curve).nodeCount = 4;
    curve.length = 12;
    FloatAt(curve, 0x5c) = 3; FloatAt(curve, 0x60) = 4; FloatAt(curve, 0x64) = 5;
    FloatAt(curve, 0x70) = 8; FloatAt(curve, 0x74) = 10;
    for (int i = 0; i < 4; ++i)
    {
        history[i].position.x = -10.0f * i;
        history[i].position.y = 100;
        history[i].position.z = static_cast<float>(i + 2);
        history[i].angle = 0;
        history[i].segmentLength = 10;
    }
    Timer(curve.secondTime, 0); Timer(curve.protectionTime, 0); Timer(Wait(curve), 0);
    g_AnimationTimeScale = 1;
    decodeCalls = controlCalls = rectangleCalls = contactCalls = grazeCalls = vmCalls = 0;
    finishControls = true; truncateOnContact = false; contactResult = 0;
    lastVm = NULL;
}
void CheckHistory(LaserCurveInf &curve, const LaserCurveNodeView *old)
{
    assert(!memcmp(history + 1, old, 3 * sizeof(*old)));
    assert(history[0].position.x == 3 && history[0].position.y == 104 && history[0].position.z == 7);
    assert(!memcmp(&curve.position, &history[0].position, sizeof(curve.position)));
    assert(history[0].angle == 0 && history[0].segmentLength == 10);
}
void Run()
{
    Fixture fixture;
    LaserCurveInf &curve = fixture.Curve();
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&reference);
    Reset(fixture);
    unsigned int expected[] = {1,4,8,0x10,0x40,0x20,0x100,0x20000,0x40000,0x800000,0x400};
    for (int i = 0; i < 11; ++i) Flags(curve) |= expected[i];
    Flags(curve) |= 0x1000;
    curve.protection = 3;
    LaserCurveNodeView old[4]; memcpy(old, history, sizeof(old));
    contactResult = 2;
    assert(curve.LaserCurveInf::Slot08() == 0);
    assert(decodeCalls == 2 && controlCalls == 11 && !memcmp(seenControls, expected, sizeof(expected)));
    assert(Flags(curve) == 0 && curve.protection == 2);
    CheckHistory(curve, old);
    assert(contactCalls == 2 && grazeCalls == 1 && rectangleCalls == 0);
    assert(contactPoints[0].x == 5 && contactPoints[0].y == 100);
    assert(contactPoints[1].x == -5 && contactWidths[0] == 4 && contactLengths[1] == 10);
    assert(vmCalls == 1 && lastVm == reinterpret_cast<AnimationVmView *>(&curve.secondVm));
    assert(curve.secondTime.previous == 0 && curve.secondTime.current == 1);

    Reset(fixture);
    Flags(curve) = 0x1000;
    Timer(Wait(curve), 2); Timer(curve.protectionTime, 3); Timer(curve.secondTime, 1);
    g_AnimationTimeScale = 0.5f;
    assert(curve.LaserCurveInf::Slot08() == 0);
    assert(Wait(curve).previous == 2 && Wait(curve).fraction == 1.5f && Wait(curve).current == 1);
    assert(curve.protectionTime.previous == 3 && curve.protectionTime.current == 2 && curve.protectionTime.fraction == 2.5f);
    assert(curve.secondTime.previous == 1 && curve.secondTime.current == 1 && curve.secondTime.fraction == 1.5f);
    // Curve head motion is the raw velocity, not scaled again here.
    assert(curve.position.x == 3 && curve.position.y == 104);

    Reset(fixture);
    for (int i = 0; i < 4; ++i) history[i].position.x = 500;
    assert(curve.LaserCurveInf::Slot08() == 1);
    assert(contactCalls == 0 && vmCalls == 0 && curve.secondTime.current == 0);

    Reset(fixture);
    for (int i = 0; i < 4; ++i) history[i].position.x = 500;
    finishControls = false; Flags(curve) = 0x400;
    assert(curve.LaserCurveInf::Slot08() == 0);
    assert(curve.protectionTime.current == -1 && contactCalls == 2 && vmCalls == 1);

    Reset(fixture);
    contactResult = 1; truncateOnContact = true;
    assert(curve.LaserCurveInf::Slot08() == 0);
    assert(rectangleCalls == 1 && contactCalls == 1 && Geometry(curve).nodeCount == 2);
    assert(vmCalls == 1 && curve.secondTime.current == 1);

    Reset(fixture);
    contactResult = 2; Timer(curve.secondTime, 1);
    assert(curve.LaserCurveInf::Slot08() == 0);
    assert(contactCalls == 2 && grazeCalls == 0 && curve.secondTime.current == 2);

    Reset(fixture);
    // Native ordered comparison includes exactly 16 units.
    FloatAt(curve, 0x74) = 8; history[0].segmentLength = 8;
    assert(curve.LaserCurveInf::Slot08() == 0 && contactCalls == 2);

    Reset(fixture);
    FloatAt(curve, 0x74) = 8; history[0].segmentLength = 7.999f;
    assert(curve.LaserCurveInf::Slot08() == 0 && contactCalls == 1);

    Reset(fixture);
    FloatAt(curve, 0x74) = 8; history[0].segmentLength = 8.001f;
    assert(curve.LaserCurveInf::Slot08() == 0 && contactCalls == 2);

    Reset(fixture);
    unsigned int nanBits = 0x7fc00000u;
    memcpy(&history[0].segmentLength, &nanBits, sizeof(nanBits));
    assert(curve.LaserCurveInf::Slot08() == 0 && contactCalls == 0 && vmCalls == 1);
}
}
int __stdcall ClassifyRotatedSecondaryContact(const CameraVector *position, float angle, float width, float length)
{
    assert(angle == 0 && contactCalls < 8);
    contactPoints[contactCalls] = *position;
    contactWidths[contactCalls] = width; contactLengths[contactCalls++] = length;
    return contactResult;
}
void __stdcall RegisterSecondaryGraze(const CameraVector *position)
{ assert(position == &reference.position); ++grazeCalls; }
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{ ++vmCalls; lastVm = vm; return 0; }
int main() { Run(); return 0; }
