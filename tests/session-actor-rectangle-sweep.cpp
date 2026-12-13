#include "SessionActorRectangleSweep.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryItemFactory.hpp"
#include "SessionLowerCleanup.hpp"
#include "StageSceneObjects.hpp"
#include <assert.h>
#include <string.h>

SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryMasterView *g_SecondaryMaster;
StageDistortionGateView *g_StageDistortionGate;
void *g_SessionOwner44f4;
namespace
{
union RecordStorage { double alignment; unsigned char bytes[sizeof(SessionActorFilesStorageView)]; } records;
union ActorStorage { double alignment; unsigned char bytes[sizeof(SecondaryActorConstructionView)]; } actors[3];
union MasterStorage { double alignment; unsigned char bytes[sizeof(SecondaryMasterView)]; } master;
union OwnerStorage { double alignment; unsigned char bytes[sizeof(SessionVmOwner43c4View)]; } sessionOwner;
struct Gate { unsigned char unknown000[0x7c]; unsigned int flags; } gate;
SecondaryMasterActorNodeView nodes[3];
SessionActorFileRecordView *cleaned[16];
CameraVector items[16];
int cleanupCalls, itemCalls, laserCalls;
bool changeGate, moveOutside;
unsigned int expectedLaserFlags;
struct TestLaser
{
    virtual void Slot00() { assert(false); }
    virtual void Slot04() { assert(false); }
    virtual void Slot08() { assert(false); }
    virtual void Slot0c() { assert(false); }
    virtual void Slot10() { assert(false); }
    virtual void Slot14() { assert(false); }
    virtual int Slot18(const CameraVector *center, const CameraVector *size, unsigned int flags, int protection)
    {
        assert(center->x == 10 && center->y == 224 && center->z == 0);
        assert(size->x == 160 && size->y == 448 && size->z == 0);
        assert(flags == expectedLaserFlags && protection == 1);
        assert(cleanupCalls == 1 && itemCalls == (changeGate ? 1 : 0));
        ++laserCalls;
        return 1;
    }
    TestLaser *previous, *next;
    int state;
    unsigned char unknown010[0x7d - 0x10];
    unsigned char enabled;
} laser;
struct LaserOwner
{
    unsigned char unknown000[0x18];
    TestLaser *first;
    unsigned char unknown01c[0x470 - 0x1c];
    CameraVector center, size;
} laserOwner;

SessionActorFileRecordView &Record(int i)
{ return reinterpret_cast<SessionActorFilesStorageView *>(records.bytes)->records[i]; }
SessionActorRecordAreaFields &Fields(int i)
{ return reinterpret_cast<SessionActorRecordAreaFields &>(Record(i)); }
SecondaryActorConstructionView &Actor(int i)
{ return *reinterpret_cast<SecondaryActorConstructionView *>(actors[i].bytes); }
void RecordAt(int index, float x, float y, int state, int filter)
{
    Record(index).state532 = static_cast<unsigned short>(state);
    Fields(index).filterValue = filter;
    Fields(index).position.x = x; Fields(index).position.y = y; Fields(index).position.z = 10;
}
void Reset()
{
    memset(&records, 0, sizeof(records)); memset(&actors, 0, sizeof(actors));
    memset(&master, 0, sizeof(master)); memset(&sessionOwner, 0, sizeof(sessionOwner));
    memset(&gate, 0, sizeof(gate)); memset(&laserOwner, 0, sizeof(laserOwner));
    cleanupCalls = itemCalls = laserCalls = 0; changeGate = moveOutside = false;
    g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(records.bytes);
    g_SecondaryMaster = reinterpret_cast<SecondaryMasterView *>(master.bytes);
    g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(&gate);
    g_SessionOwner44f4 = &laserOwner;
    laserOwner.first = &laser; laser.next = NULL; laser.state = 0; laser.enabled = 1;
    for (int i = 0; i < 3; ++i)
    {
        nodes[i].actor = reinterpret_cast<SecondaryActorDeleteView *>(&Actor(i));
        nodes[i].next = i < 2 ? nodes + i + 1 : NULL;
        Actor(i).state.world.position.x = 10; Actor(i).state.world.position.y = 224;
        Actor(i).state.flags = i < 2 ? 0x800 : 0;
        Actor(i).state.counter.value = 200000;
    }
    Actor(1).state.counter.flags = 1; Actor(1).state.counter.scaled = 700000;
    Actor(1).state.counter.baseline = 100;
    g_SecondaryMaster->first = nodes;
}
void Run()
{
    Reset();
    CameraVector center = {10,224,0}, size = {160,448,0};
    RecordAt(0, -70,224,2,0); RecordAt(1,90,448,2,0); RecordAt(2,90.01f,224,2,0);
    RecordAt(3,10,224,3,0); RecordAt(4,10,224,2,1); RecordAt(5,10,224,0,0);
    RecordAt(1999,10,224,2,0); RecordAt(2000,10,224,2,0);
    assert(CleanupSessionActorRecordsInRectangle(&center,&size,1) == 0);
    assert(cleanupCalls == 3 && itemCalls == 3);
    assert(cleaned[0] == &Record(0) && cleaned[1] == &Record(1) && cleaned[2] == &Record(1999));
    assert(Record(2000).state532 == 2 && Actor(0).state.counter.value == 200000);
    assert(items[0].x == -70 && items[1].y == 448 && items[2].z == 10);

    Reset(); RecordAt(0,10,224,2,0); moveOutside = true;
    assert(CleanupSessionActorRecordsInRectangle(&center,&size,1) == 0);
    assert(cleanupCalls == 1 && itemCalls == 0); // Outside test follows cleanup.

    Reset(); RecordAt(0,10,224,2,0); size.x = size.y = -80;
    assert(CleanupSessionActorRecordsInRectangle(&center,&size,1) == 0);
    assert(cleanupCalls == 0 && itemCalls == 2);
    assert(Actor(0).state.counter.value == 100001);
    assert(Actor(1).state.counter.scaled == 600001);
    assert(Actor(1).state.counter.value == (600001 - 700) / 7 + 100);
    assert(Actor(2).state.counter.value == 200000);

    Reset(); size.x = 160; size.y = 448;
    RecordAt(0,10,224,2,0); unsigned int nan = 0x7fc12345; memcpy(&Fields(0).position.x,&nan,4);
    assert(CleanupSessionActorRecordsInRectangle(&center,&size,0) == 0);
    assert(cleanupCalls == 1 && itemCalls == 0); // Unordered record coordinates pass ordered rejects.

    for (int locked = 0; locked < 2; ++locked)
    {
        Reset(); RecordAt(0,10,224,2,0);
        *reinterpret_cast<float *>(sessionOwner.bytes+0x508) = 10;
        gate.flags = locked ? 0x101 : 0x100;
        changeGate = !locked; expectedLaserFlags = 0;
        assert(SweepSessionOwner43c4Rectangle(reinterpret_cast<SessionVmOwner43c4View *>(sessionOwner.bytes)) == 0);
        assert(cleanupCalls == 1 && laserCalls == 1 && itemCalls == (locked ? 0 : 1));
        assert(laserOwner.center.x == 10 && laserOwner.center.y == 224 && laserOwner.center.z == 0);
        assert(laserOwner.size.x == 160 && laserOwner.size.y == 448 && laserOwner.size.z == 0);
    }
}
}
int __stdcall BeginSessionActorRecordCleanup(SessionActorFileRecordView *record)
{
    cleaned[cleanupCalls++] = record;
    record->state532 = 3;
    if (changeGate) gate.flags |= 1;
    if (moveOutside) reinterpret_cast<SessionActorRecordAreaFields *>(record)->position.x = 500;
    return 0;
}
SecondaryItemView *__stdcall CreateSecondaryItem(int type, const CameraVector *position, float angle, float speed)
{
    assert(type == 9 && angle == -1.5707963705062866f && speed == 0.6000000238418579f);
    items[itemCalls++] = *position;
    return NULL;
}
int main() { Run(); return 0; }
