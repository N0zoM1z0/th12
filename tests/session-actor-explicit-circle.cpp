#include "SessionActorExplicitCircle.hpp"
#include "SessionActorUpperSweep.hpp"
#include "SecondaryActorArea.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryItemFactory.hpp"
#include "StageSceneObjects.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryMasterView *g_SecondaryMaster;
StageDistortionGateView *g_StageDistortionGate;

namespace
{
SessionActorFilesStorageView *owner, *otherOwner;
SecondaryActorConstructionView *actors[3];
SecondaryMasterActorNodeView nodes[3];
struct Gate { unsigned char unknown000[0x78]; int phase; unsigned int flags; } gate;
SessionActorFileRecordView *cleaned[16];
CameraVector items[16];
int cleanupCalls, itemCalls;
bool moveAfterCleanup, unlinkAfterItem;

SessionActorRecordAreaFields &Fields(int index)
{
    return reinterpret_cast<SessionActorRecordAreaFields &>(owner->records[index]);
}
void RecordAt(int index, float x, float y, unsigned short state, int filter)
{
    owner->records[index].state532 = state;
    Fields(index).filterValue = filter;
    Fields(index).position.x = x;
    Fields(index).position.y = y;
    Fields(index).position.z = 10;
    Fields(index).width = 4;
}
void Reset()
{
    memset(owner, 0, sizeof(*owner));
    memset(otherOwner, 0, sizeof(*otherOwner));
    otherOwner->records[0].state532 = 2;
    memset(&gate, 0, sizeof(gate));
    cleanupCalls = itemCalls = 0;
    moveAfterCleanup = unlinkAfterItem = false;
    for (int i = 0; i < 3; ++i)
    {
        memset(actors[i], 0, sizeof(*actors[i]));
        nodes[i].actor = reinterpret_cast<SecondaryActorDeleteView *>(actors[i]);
        nodes[i].next = i < 2 ? nodes + i + 1 : 0;
        actors[i]->state.world.position.x = 0;
        actors[i]->state.world.position.y = 100;
        actors[i]->state.flags = i < 2 ? 0x800 : 0;
        actors[i]->state.counter.value = 200000;
    }
    actors[1]->state.counter.flags = 1;
    actors[1]->state.counter.scaled = 700000;
    actors[1]->state.counter.baseline = 100;
    g_SecondaryMaster->first = nodes;
}
float NaN()
{
    unsigned int bits = 0x7fc12345;
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}
void OwnedRecordSweep()
{
    Reset();
    CameraVector center = {0, 100, 0};
    RecordAt(0, 12, 100, 2, 0);
    RecordAt(1, 12.125f, 100, 2, 0);
    RecordAt(2, 0, 100, 3, 0);
    RecordAt(3, 0, 100, 2, 1);
    RecordAt(4, 0, 100, 0, 0);
    RecordAt(5, 0, 100, 4, 0);
    RecordAt(6, NaN(), 100, 2, 0);
    RecordAt(1999, 0, 100, 2, 0);
    RecordAt(2000, 0, 100, 2, 0);
    assert(CleanupSessionActorRecordsInOwnedCircle(owner, &center, 10, 0, 1) == 0);
    assert(cleanupCalls == 4 && !itemCalls);
    assert(cleaned[0] == &owner->records[0] && cleaned[1] == &owner->records[5] &&
        cleaned[2] == &owner->records[6] && cleaned[3] == &owner->records[1999]);
    assert(owner->records[2000].state532 == 2 && otherOwner->records[0].state532 == 2);
    assert(actors[0]->state.counter.value == 100001);
    assert(actors[1]->state.counter.scaled == 600001);
    assert(actors[1]->state.counter.value == (600001 - 700) / 7 + 100);
    assert(actors[2]->state.counter.value == 200000);

    for (int phase = 95; phase <= 100; ++phase)
    {
        Reset(); gate.flags = 1; gate.phase = phase;
        RecordAt(0, 12, 100, 2, 0);
        RecordAt(1, 13, 100, 2, 0);
        actors[0]->state.world.position.x = 27;
        bool scaled = phase >= 96 && phase <= 99;
        assert(CleanupSessionActorRecordsInOwnedCircle(owner, &center, 30, 0, 0) == 0);
        assert(cleanupCalls == (scaled ? 1 : 2));
        assert(actors[0]->state.counter.value == (scaled ? 200000 : 100001));
    }
    Reset(); RecordAt(0, 0, 100, 2, 1);
    g_SecondaryMaster->first = 0;
    assert(CleanupSessionActorRecordsInOwnedCircle(owner, &center, 10, 1, 0) == 0);
    assert(cleanupCalls == 1 && itemCalls == 1 && items[0].z == 10);
    Reset(); RecordAt(0, 0, 100, 2, 0); moveAfterCleanup = true;
    g_SecondaryMaster->first = 0;
    assert(CleanupSessionActorRecordsInOwnedCircle(owner, &center, 10, 1, 0) == 0);
    assert(cleanupCalls == 1 && !itemCalls);
}
void UpperSweep()
{
    Reset();
    CameraVector center = {0, 100, 0};
    RecordAt(0, -10, 100, 2, 0);
    RecordAt(1, 10, 100, 2, 0);
    RecordAt(2, 10.125f, 90, 2, 0);
    RecordAt(3, 0, 100.125f, 2, 0);
    RecordAt(4, 0, 90, 2, 1);
    RecordAt(5, 0, 90, 3, 0);
    RecordAt(6, NaN(), 90, 2, 0);
    RecordAt(7, 0, NaN(), 2, 0);
    RecordAt(1999, 0, 99, 4, 0);
    RecordAt(2000, 0, 90, 2, 0);
    actors[0]->state.world.position.x = -10;
    actors[0]->state.world.position.y = 100; // Unlike records, actors exclude equality.
    actors[1]->state.world.position.x = 10;
    actors[1]->state.world.position.y = 99;
    assert(CleanupSessionActorRecordsAboveLine(owner, &center, 10, 0, 1) == 0);
    assert(cleanupCalls == 5 && !itemCalls);
    assert(cleaned[0] == owner->records && cleaned[1] == owner->records + 1 &&
        cleaned[2] == owner->records + 6 && cleaned[3] == owner->records + 7 &&
        cleaned[4] == owner->records + 1999);
    assert(actors[0]->state.counter.value == 200000 && actors[1]->state.counter.scaled == 600001);
    assert(owner->records[2000].state532 == 2 && otherOwner->records[0].state532 == 2);
    for (int phase = 95; phase <= 100; ++phase)
    {
        Reset(); gate.flags = 1; gate.phase = phase;
        RecordAt(0, 10, 99, 2, 0); RecordAt(1, 11, 99, 2, 0);
        actors[0]->state.world.position.x = 11; actors[0]->state.world.position.y = 99;
        bool scaled = phase >= 96 && phase <= 99;
        assert(CleanupSessionActorRecordsAboveLine(owner, &center, 30, 0, 0) == 0);
        assert(cleanupCalls == (scaled ? 1 : 2));
        assert(actors[0]->state.counter.value == (scaled ? 200000 : 100001));
    }
    Reset(); actors[0]->state.world.position.x = NaN();
    actors[1]->state.world.position.y = NaN();
    DamageSecondaryActorsAboveLine(&center, 10, 1);
    assert(actors[0]->state.counter.value == 200000 && actors[1]->state.counter.scaled == 700000);
    assert(!itemCalls);
    Reset(); actors[0]->state.world.position.y = actors[1]->state.world.position.y = 99;
    unlinkAfterItem = true;
    DamageSecondaryActorsAboveLine(&center, 10, 1);
    assert(itemCalls == 2 && actors[1]->state.counter.scaled == 600001);
    Reset(); RecordAt(0, 0, 99, 2, 0); g_SecondaryMaster->first = 0;
    moveAfterCleanup = true;
    assert(CleanupSessionActorRecordsAboveLine(owner, &center, 10, 1, 0) == 0);
    assert(cleanupCalls == 1 && !itemCalls);
    // The boundary addition must not round to float before the comparison.
    Reset(); center.x = 16777216.0f;
    RecordAt(0, 16777218.0f, 99, 2, 0);
    actors[0]->state.world.position.x = 16777218.0f;
    actors[0]->state.world.position.y = 99;
    assert(CleanupSessionActorRecordsAboveLine(owner, &center, 1.5f, 0, 0) == 0);
    assert(!cleanupCalls && actors[0]->state.counter.value == 200000);
}
void ActorSweep(void (__stdcall *sweep)(const CameraVector *, float, int))
{
    Reset();
    CameraVector center = {0, 100, 0};
    actors[0]->state.world.position.x = 26;
    actors[1]->state.world.position.x = 26.125f;
    sweep(&center, 10, 1);
    assert(actors[0]->state.counter.value == 100001 && actors[1]->state.counter.scaled == 700000);
    assert(itemCalls == 1 && items[0].x == 26);
    Reset(); actors[0]->state.world.position.x = NaN();
    sweep(&center, 10, 0);
    assert(actors[0]->state.counter.value == 200000 && actors[1]->state.counter.scaled == 600001);
    Reset(); center.x = -194; actors[0]->state.world.position.x = -194;
    actors[1]->state.world.position.x = -193.875f;
    sweep(&center, 10, 1);
    assert(actors[0]->state.counter.value == 100001 && actors[1]->state.counter.scaled == 600001);
    assert(itemCalls == 1 && items[0].x == -193.875f);
    Reset(); center.x = 0; unlinkAfterItem = true;
    sweep(&center, 10, 1);
    assert(itemCalls == 2 && actors[1]->state.counter.scaled == 600001);
}
}

// Test observation boundaries only: the production cleanup and item factory
// are the real maintained owners in the selected linked comparison graph.
int __stdcall BeginSessionActorRecordCleanup(SessionActorFileRecordView *record)
{
    cleaned[cleanupCalls++] = record;
    if (record->state532 == 1 || record->state532 == 2) record->state532 = 3;
    if (moveAfterCleanup) reinterpret_cast<SessionActorRecordAreaFields *>(record)->position.x = 500;
    return 0;
}
SecondaryItemView *__stdcall CreateSecondaryItem(int type, const CameraVector *position,
    float angle, float speed)
{
    assert(type == 9 && angle == -1.5707963705062866f && speed == 0.6000000238418579f);
    items[itemCalls++] = *position;
    if (unlinkAfterItem) nodes[0].next = 0;
    return 0;
}
int main()
{
    owner = static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(*owner)));
    otherOwner = static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(*otherOwner)));
    g_SecondaryMaster = static_cast<SecondaryMasterView *>(calloc(1, sizeof(*g_SecondaryMaster)));
    assert(owner && otherOwner && g_SecondaryMaster);
    g_SecondaryActorFiles = reinterpret_cast<SecondaryHostFilesView *>(otherOwner);
    g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(&gate);
    for (int i = 0; i < 3; ++i)
    {
        actors[i] = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(*actors[i])));
        assert(actors[i]);
    }
    OwnedRecordSweep();
    UpperSweep();
    ActorSweep(DamageSecondaryActorsInOwnedCircle);
    ActorSweep(DamageSecondaryActorsInCircle);
    for (int i = 0; i < 3; ++i) free(actors[i]);
    free(g_SecondaryMaster); free(otherOwner); free(owner);
    return 0;
}
