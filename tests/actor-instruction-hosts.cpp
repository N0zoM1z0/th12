#include "SecondaryInstructionRecords.hpp"
#include "SecondaryActorLookup.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionDistortion.hpp"
#include "AnimationVmBindings.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>

SecondaryMasterView *g_SecondaryMaster;
void *g_SessionOwner43e4, *g_SessionOwner44f4;
StageDistortionGateView *g_StageDistortionGate;
RenderBatchView *g_RenderBatch;

int main()
{
    assert(!SecondaryActorIdExists(0) && !FindSecondaryActorById(0));
    g_SecondaryMaster = static_cast<SecondaryMasterView *>(calloc(1, sizeof(SecondaryMasterView)));
    assert(g_SecondaryMaster);
    assert(!SecondaryActorIdExists(7) && !FindSecondaryActorById(7));
    SecondaryActorConstructionView *actors = static_cast<SecondaryActorConstructionView *>(
        calloc(3, sizeof(SecondaryActorConstructionView)));
    assert(actors);
    actors[0].unknown27b4 = actors[2].unknown27b4 = 7;
    actors[1].unknown27b4 = 0x80000001;
    SecondaryMasterActorNodeView nodes[3] = {
        { reinterpret_cast<SecondaryActorDeleteView *>(&actors[0]), &nodes[1] },
        { reinterpret_cast<SecondaryActorDeleteView *>(&actors[1]), &nodes[2] },
        { reinterpret_cast<SecondaryActorDeleteView *>(&actors[2]), 0 }
    };
    g_SecondaryMaster->first = nodes;
    assert(SecondaryActorIdExists(7) == 1 && FindSecondaryActorById(7) == actors);
    assert(SecondaryActorIdExists(0x80000001) == 1 &&
        FindSecondaryActorById(0x80000001) == actors + 1);
    assert(!SecondaryActorIdExists(99) && !FindSecondaryActorById(99));

    SessionHostStorageView *host = static_cast<SessionHostStorageView *>(
        calloc(1, sizeof(SessionHostStorageView)));
    assert(host);
    g_SessionOwner43e4 = host;
    unsigned int *pairs = reinterpret_cast<unsigned int *>(host->unknown6cf8);
    pairs[2] = 0x11223344;
    SetActorInstructionHostPair(0, -13, -0.0f);
    SetActorInstructionHostPair(3, 0x12345678, 1.5f);
    assert(pairs[0] == 0x80000000 && pairs[1] == static_cast<unsigned int>(-13));
    assert(pairs[2] == 0x11223344 && pairs[6] == 0x3fc00000 && pairs[7] == 0x12345678);
    unsigned int retention[0x90 / 4] = { 0 };
    retention[0x8c / 4] = 0x87654321;
    host->animations = reinterpret_cast<SessionRetentionAnimationsPrefixView *>(retention);
    assert(static_cast<unsigned int>(ReadActorInstructionRetentionValue()) == 0x87654321);

    SessionListOwner44f4PrefixView list = { 0 };
    g_SessionOwner44f4 = &list;
    assert(!FindSessionInstructionObject(7));
    SessionInstructionObjectView objects[2];
    memset(objects, 0, sizeof(objects));
    objects[0].id = objects[1].id = 7;
    objects[0].next = &objects[1];
    list.first = objects;
    assert(!FindSessionInstructionObject(0) && !FindSessionInstructionObject(99));
    assert(FindSessionInstructionObject(7) == objects);
    objects[0].id = 0;
    assert(FindSessionInstructionObject(7) == objects + 1);
    // The actor master and this session list have independent ID namespaces.
    assert(FindSecondaryActorById(7) == actors);
    CameraVector value;
    unsigned int bits[3] = { 0x80000000, 0x7fc12345, 0xff800000 };
    memcpy(&value, bits, sizeof(value));
    objects[1].SetVector(&value);
    assert(!memcmp(&objects[1].vector460, bits, sizeof(bits)));

    unsigned char recordBytes[sizeof(ActorInstructionRecord208)];
    memset(recordBytes, 0xa5, sizeof(recordBytes));
    ActorInstructionRecord208 *record = new (recordBytes) ActorInstructionRecord208;
    assert(record->speed == 8.0f);
    for (unsigned int i = 0; i < sizeof(recordBytes); ++i)
        if (i < 0x2c || i >= 0x30) assert(recordBytes[i] == 0);
    SecondaryConstructionSlot *slots = actors[0].state.slots;
    memset(slots, 0xa5, sizeof(actors[0].state.slots));
    const char script[] = "threshold";
    SetSecondaryActorThresholdScripts(actors, 7, -19, script);
    assert(static_cast<unsigned int>(slots[7].lifeThreshold) == 0xa5a5a5a5);
    assert(slots[7].frameLimit == -19 && slots[7].lifeScript == script && slots[7].frameScript == script);
    assert(static_cast<unsigned int>(slots[6].frameLimit) == 0xa5a5a5a5);

    AnimationBindingListsView *animations = static_cast<AnimationBindingListsView *>(
        calloc(1, sizeof(AnimationBindingListsView)));
    assert(animations);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(animations);
    AnimationBindingVmView vm = { 0 }, child = { 0 };
    AnimationBindingNodeView vmNode = { &vm, 0 }, childNode = { &child, 0 };
    vm.id = 9; vm.flags = 0x20; vm.related = &childNode;
    child.flags = 0x40;
    animations->first = &vmNode;
    SessionDistortionFields gate = { 0 };
    g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(&gate);
    gate.primaryId = 0x101;
    gate.animationIds[0] = 0x102;
    gate.animationIds[1] = 0x103;
    gate.animationIds[2] = 0x104;
    gate.positionId = 9; gate.flags = 0x80000001;
    ReleaseActorInstructionDistortion();
    assert(gate.flags == 0x80000011 && gate.positionId == 0);
    assert(vm.flags == 0x10000020 && child.flags == 0x10000040);
    gate.positionId = 99;
    ReleaseActorInstructionDistortion();
    assert(gate.positionId == 0 && gate.flags == 0x80000011);
    assert(gate.primaryId == 0x101 && gate.animationIds[0] == 0x102 &&
        gate.animationIds[1] == 0x103 && gate.animationIds[2] == 0x104);
    free(animations); free(host); free(actors); free(g_SecondaryMaster);
    return 0;
}
