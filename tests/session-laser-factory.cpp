#include "LaserDataConstruction.hpp"
#include "SessionLaserFactory.hpp"
#include <assert.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;
void *g_SessionOwner44f4;

namespace
{
struct FactoryOwnerFixture
{
    unsigned char unknown000[0x10];
    LaserDataInf sentinel;
    LaserDataInf *last;
    int count;
    unsigned int serial;
    unsigned char unknown470[0x20];
    FactoryOwnerFixture()
    {
        memset(unknown000, 0, sizeof(unknown000));
        memset(unknown470, 0, sizeof(unknown470));
        sentinel.previous = 0;
        sentinel.next = 0;
        last = &sentinel;
        count = 0;
        serial = 0xFFFF;
        g_SessionOwner44f4 = this;
    }
};
typedef char FactoryOwnerLayout[(
    offsetof(FactoryOwnerFixture, sentinel) == 0x10 &&
    offsetof(FactoryOwnerFixture, last) == 0x464 &&
    offsetof(FactoryOwnerFixture, count) == 0x468 &&
    offsetof(FactoryOwnerFixture, serial) == 0x46c) ? 1 : -1];

struct CapturedSettings
{
    unsigned int words[12];
};
CapturedSettings g_Expected;
CapturedSettings g_Nested;
CapturedSettings g_Observed;
const CapturedSettings *g_ExpectedSettings = &g_Expected;
int g_ObservedFamily = -1;
int g_InitializerCalls;
bool g_ReenterOnLine;

unsigned int ObjectId(LaserDataInf *object)
{
    return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(object) + 0x80);
}

void Capture(LaserDataInf *object, int family, const void *settings)
{
    assert(settings == g_ExpectedSettings);
    FactoryOwnerFixture *owner = static_cast<FactoryOwnerFixture *>(g_SessionOwner44f4);
    assert(owner->last == object);
    assert(object->previous->next == object);
    assert(object->next == 0);
    assert(ObjectId(object) == owner->serial);
    assert(owner->count > 0 && owner->count <= 256);
    memcpy(&g_Observed, settings, sizeof(g_Observed));
    g_ObservedFamily = family;
    ++g_InitializerCalls;
    if (g_ReenterOnLine)
    {
        assert(family == 0 && owner->count == 1);
        g_ReenterOnLine = false;
        unsigned int serial = owner->serial;
        g_ExpectedSettings = &g_Nested;
        unsigned int nested = reinterpret_cast<const SessionLaserFactorySettingsView *>(&g_Nested)->CreateSessionLaser(2);
        g_ExpectedSettings = &g_Expected;
        assert(nested == serial + 1 && owner->count == 2);
        assert(owner->last->previous == object && object->next == owner->last);
    }
}
}

// This fixture isolates factory dispatch. The concrete initialization bodies
// are tested in their own linked units; these overrides only record the virtual
// initializer selected by the factory.
void LaserLineInf::Slot00() {}
int LaserLineInf::Slot04(const void *settings) { Capture(this, 0, settings); return 0; }
int LaserLineInf::Slot08() { return 0; }
int LaserLineInf::Slot0c() { return 0; }
int LaserLineInf::Unlink() { return 0; }
int LaserLineInf::Transition(int, int) { return 0; }
int LaserLineInf::Slot18(const CameraVector *, const CameraVector *, unsigned int, int) { return 0; }
int LaserLineInf::ApplyArea(const CameraVector *, float, unsigned int, int) { return 0; }
int LaserLineInf::Slot24(const CameraVector *, float) { return 0; }
int LaserLineInf::Slot2c() { return 0; }
int LaserLineInf::Slot34() { return 0; }
int LaserLineInf::Slot40() { return 0; }

void LaserInfiniteInf::Slot00() {}
int LaserInfiniteInf::Slot04(const void *settings) { Capture(this, 1, settings); return 0; }
int LaserInfiniteInf::Slot08() { return 0; }
int LaserInfiniteInf::Slot0c() { return 0; }
int LaserInfiniteInf::Unlink() { return 0; }
int LaserInfiniteInf::Transition(int, int) { return 0; }
int LaserInfiniteInf::Slot18(const CameraVector *, const CameraVector *, unsigned int, int) { return 0; }
int LaserInfiniteInf::ApplyArea(const CameraVector *, float, unsigned int, int) { return 0; }
int LaserInfiniteInf::Slot24(const CameraVector *, float) { return 0; }

void LaserCurveInf::Slot00() {}
int LaserCurveInf::Slot04(const void *settings) { Capture(this, 2, settings); return 0; }
int LaserCurveInf::Slot08() { return 0; }
int LaserCurveInf::Slot0c() { return 0; }
int LaserCurveInf::Unlink() { return 0; }
int LaserCurveInf::Transition(int, int) { return 0; }
int LaserCurveInf::Slot18(const CameraVector *, const CameraVector *, unsigned int, int) { return 0; }
int LaserCurveInf::ApplyArea(const CameraVector *, float, unsigned int, int) { return 0; }
int LaserCurveInf::Slot24(const CameraVector *, float) { return 0; }
int LaserCurveInf::Slot2c() { return 0; }
int LaserCurveInf::Slot30() { return 0; }
int LaserCurveInf::Slot34() { return 0; }
int LaserCurveInf::Slot50() { return 0; }

namespace
{
void CheckFactoryFamily(FactoryOwnerFixture &owner, int family, unsigned int expectedSerial)
{
    LaserDataInf *previous = owner.last;
    g_ObservedFamily = -1;
    g_InitializerCalls = 0;
    memset(&g_Observed, 0, sizeof(g_Observed));
    unsigned int returned = reinterpret_cast<const SessionLaserFactorySettingsView *>(&g_Expected)->CreateSessionLaser(family);
    assert(returned == expectedSerial);
    assert(owner.serial == expectedSerial);
    assert(owner.count == family + 1);
    assert(g_InitializerCalls == 1);
    assert(g_ObservedFamily == family);
    assert(memcmp(&g_Observed, &g_Expected, sizeof(g_Expected)) == 0);
    assert(owner.last != &owner.sentinel);
    assert(owner.last->previous == previous);
    assert(previous->next == owner.last);
    assert(owner.sentinel.next != 0);
    assert(owner.last->next == 0);
    assert(ObjectId(owner.last) == expectedSerial);
}

void FamiliesAndListPublication()
{
    FactoryOwnerFixture owner;
    for (unsigned int i = 0; i < 12; ++i)
        g_Expected.words[i] = 0x13570000u + i * 0x101u;

    CheckFactoryFamily(owner, 0, 0x10000);
    LaserDataInf *line = owner.last;
    assert(line->previous == &owner.sentinel);
    assert(owner.sentinel.next == line);

    CheckFactoryFamily(owner, 1, 0x10001);
    LaserDataInf *infinite = owner.last;
    assert(infinite->previous == line);
    assert(line->next == infinite);

    CheckFactoryFamily(owner, 2, 0x10002);
    LaserDataInf *curve = owner.last;
    assert(curve->previous == infinite);
    assert(infinite->next == curve);
    assert(curve->next == 0);
    assert(owner.count == 3);
}

void InvalidFamilyConsumesSerialOnly()
{
    FactoryOwnerFixture owner;
    g_InitializerCalls = 0;
    LaserDataInf *sentinelNext = owner.sentinel.next;
    unsigned int returned = reinterpret_cast<const SessionLaserFactorySettingsView *>(&g_Expected)->CreateSessionLaser(3);
    assert(returned == 0x10000);
    assert(owner.serial == 0x10000);
    assert(owner.count == 0);
    assert(owner.last == &owner.sentinel);
    assert(owner.sentinel.next == sentinelNext);
    assert(g_InitializerCalls == 0);
}

void CapacityAllows256thThenRejects257th()
{
    FactoryOwnerFixture owner;
    g_InitializerCalls = 0;
    owner.count = 255;
    owner.serial = 0x23456;
    unsigned int returned = reinterpret_cast<const SessionLaserFactorySettingsView *>(&g_Expected)->CreateSessionLaser(0);
    assert(returned == 0x23457);
    assert(owner.count == 256);
    assert(owner.serial == 0x23457);
    assert(owner.last != &owner.sentinel);
    assert(owner.sentinel.next == owner.last);
    assert(g_InitializerCalls == 1);

    LaserDataInf *last = owner.last;
    returned = reinterpret_cast<const SessionLaserFactorySettingsView *>(&g_Expected)->CreateSessionLaser(0);
    assert(returned == 0);
    assert(owner.count == 256);
    assert(owner.serial == 0x23457);
    assert(owner.last == last);
    assert(g_InitializerCalls == 1);
}

void InitializerCanObserveAndExtendPublishedList()
{
    FactoryOwnerFixture owner;
    g_InitializerCalls = 0;
    g_ReenterOnLine = true;
    memset(&g_Nested, 0x32, sizeof(g_Nested));
    unsigned int returned = reinterpret_cast<const SessionLaserFactorySettingsView *>(&g_Expected)->CreateSessionLaser(0);
    // The outer factory reloads the owner's serial after the initializer,
    // rather than returning the serial it assigned to the first object.
    assert(!g_ReenterOnLine && g_InitializerCalls == 2 && g_ObservedFamily == 2);
    assert(returned == 0x10001 && owner.serial == returned);
    assert(owner.count == 2 && ObjectId(owner.last) == 0x10001);
    assert(ObjectId(owner.sentinel.next) == 0x10000);
    assert(owner.sentinel.next->next == owner.last);
    assert(memcmp(&g_Observed, &g_Nested, sizeof(g_Nested)) == 0);
}

void SerialClampAfterIncrement()
{
    FactoryOwnerFixture owner;
    g_InitializerCalls = 0;
    owner.serial = 7;
    unsigned int returned = reinterpret_cast<const SessionLaserFactorySettingsView *>(&g_Expected)->CreateSessionLaser(3);
    assert(returned == 0x10000);
    assert(owner.serial == 0x10000);
    assert(owner.count == 0);
    assert(owner.last == &owner.sentinel);
}
}

int main()
{
    FamiliesAndListPublication();
    InvalidFamilyConsumesSerialOnly();
    CapacityAllows256thThenRejects257th();
    InitializerCanObserveAndExtendPublishedList();
    SerialClampAfterIncrement();
    return 0;
}
