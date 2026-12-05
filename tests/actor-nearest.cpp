#include "SecondaryActorNearest.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SecondaryMasterView *g_SecondaryMaster;

namespace
{
float FromBits(unsigned int bits)
{
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

void SetActor(SecondaryActorConstructionView *actor, float x, float y,
    float z, unsigned int flags)
{
    actor->state.world.position.x = x;
    actor->state.world.position.y = y;
    actor->state.world.position.z = z;
    actor->state.flags = flags;
}
}

int main()
{
    // The lookup reads only these physical fields. No virtual methods or
    // actor constructors are exercised by this bounded synthetic fixture.
    g_SecondaryMaster = static_cast<SecondaryMasterView *>(
        calloc(1, sizeof(SecondaryMasterView)));
    SecondaryActorConstructionView *actors =
        static_cast<SecondaryActorConstructionView *>(
            calloc(5, sizeof(SecondaryActorConstructionView)));
    assert(g_SecondaryMaster && actors);

    CameraVector origin = {0.0f, 0.0f, 0.0f};
    assert(!FindNearestSecondaryActor(&origin, 100.0f));
    SetActor(actors + 0, 4.0f, 0.0f, 0.0f, 0);
    SetActor(actors + 1, 1.0f, 0.0f, 0.0f, 0x21);
    SetActor(actors + 2, 2.0f, 0.0f, 10000.0f, 0);
    SetActor(actors + 3, -2.0f, 0.0f, 0.0f, 0);
    SetActor(actors + 4, 0.0f, 0.0f, 0.0f, 0x4000000);

    SecondaryMasterActorNodeView nodes[5];
    for (int i = 0; i < 5; ++i)
    {
        nodes[i].actor = reinterpret_cast<SecondaryActorDeleteView *>(actors + i);
        nodes[i].next = i == 4 ? 0 : nodes + i + 1;
    }
    g_SecondaryMaster->first = nodes;
    assert(!FindNearestSecondaryActor(&origin, 2.0f));
    assert(FindNearestSecondaryActor(&origin, 2.25f) == actors + 2);
    assert(FindNearestSecondaryActor(&origin, -2.25f) == actors + 2);
    assert(FindNearestSecondaryActor(&origin, 100.0f) == actors + 2);

    // Each exclusion bit individually suppresses the nearer candidate.
    const unsigned int excluded[] = {1, 0x20, 0x2000000, 0x4000000};
    for (int i = 0; i < 4; ++i)
    {
        actors[1].state.flags = excluded[i];
        assert(FindNearestSecondaryActor(&origin, 100.0f) == actors + 2);
    }
    actors[1].state.flags = 0x80;
    assert(FindNearestSecondaryActor(&origin, 100.0f) == actors + 1);

    // Tie retention follows list order, not actor address.
    nodes[0].next = nodes + 3;
    nodes[3].next = nodes + 2;
    nodes[2].next = nodes + 4;
    assert(FindNearestSecondaryActor(&origin, 100.0f) == actors + 3);
    assert(g_SecondaryMaster->first == nodes && nodes[0].next == nodes + 3);

    // Unordered coordinates and limits never replace a result.
    actors[3].state.world.position.x = FromBits(0x7fc00001);
    assert(FindNearestSecondaryActor(&origin, 100.0f) == actors + 2);
    assert(!FindNearestSecondaryActor(&origin, FromBits(0x7fc00001)));

    actors[4].state.flags = 0;
    assert(FindNearestSecondaryActor(&origin, 100.0f) == actors + 4);
    assert(!FindNearestSecondaryActor(&origin, 0.0f));
    assert(!FindNearestSecondaryActor(&origin, 1.0e-23f));
    free(actors);
    free(g_SecondaryMaster);
    g_SecondaryMaster = 0;
    return 0;
}
