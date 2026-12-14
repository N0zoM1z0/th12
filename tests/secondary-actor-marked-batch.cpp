#include "SecondaryActorMarkedBatch.hpp"
#include "SecondaryActorGlobals.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

SecondaryMasterView *g_SecondaryMaster;

int main()
{
    const int count = 6;
    g_SecondaryMaster = static_cast<SecondaryMasterView *>(calloc(1, sizeof(SecondaryMasterView)));
    SecondaryActorConstructionView *actors =
        static_cast<SecondaryActorConstructionView *>(malloc(count * sizeof(*actors)));
    SecondaryActorConstructionView *expected =
        static_cast<SecondaryActorConstructionView *>(malloc(count * sizeof(*expected)));
    assert(g_SecondaryMaster && actors && expected);
    assert(SubtractMarkedSecondaryActorCounters() == 0);
    assert(RequestMarkedSecondaryActorState() == 0);
    assert(TransitionMarkedSecondaryActors() == 0);

    memset(actors, 0xa5, count * sizeof(*actors));
    SecondaryMasterActorNodeView nodes[count], saved[count];
    const unsigned int flags[count] = {0x400, 0, 0x401, 0x500, 0x80000500, 0x80000100};
    const int values[count] = {200000, 800, 15, INT_MIN, -20, 200000};
    const int scaled[count] = {0, 0, -90000, INT_MIN, INT_MAX, 42};
    const int baseline[count] = {0, 0, 123, INT_MAX, INT_MIN, -1};
    for (int i = 0; i < count; ++i)
    {
        SecondaryActorConstructionState &state = actors[i].state;
        state.flags = flags[i];
        state.counter.value = values[i];
        state.counter.scaled = scaled[i];
        state.counter.baseline = baseline[i];
        state.counter.flags = i == 0 || i == 3 ? 0xfffffffeu : 0x80000001u;
        nodes[i].actor = reinterpret_cast<SecondaryActorDeleteView *>(actors + i);
        nodes[i].next = i == count - 1 ? 0 : nodes + i + 1;
    }
    g_SecondaryMaster->first = nodes;
    g_SecondaryMaster->last = nodes + count - 1;
    g_SecondaryMaster->count = count;
    memcpy(saved, nodes, sizeof(nodes));
    memcpy(expected, actors, count * sizeof(*actors));

    // Compare the native inlined arithmetic with the independently exact counter owner.
    for (int pass = 0; pass < 2; ++pass)
    {
        for (int i = 0; i < count; ++i)
            if (expected[i].state.flags & 0x400)
                expected[i].state.counter.Subtract(99999);
        assert(SubtractMarkedSecondaryActorCounters() == 0);
        assert(!memcmp(actors, expected, count * sizeof(*actors)));
    }

    for (int i = 0; i < count; ++i)
        if (expected[i].state.flags & 0x400)
            SecondaryVariables(expected + i).integers[1] = 1;
    assert(RequestMarkedSecondaryActorState() == 0);
    assert(!memcmp(actors, expected, count * sizeof(*actors)));
    for (int i = 0; i < count; ++i)
        if (expected[i].state.flags & 0x400)
            expected[i].state.flags = (expected[i].state.flags & ~0x400u) | 0x100u;
    assert(TransitionMarkedSecondaryActors() == 0);
    assert(!memcmp(actors, expected, count * sizeof(*actors)));

    // After transition there are no eligible actors. Nothing may be modified.
    assert(SubtractMarkedSecondaryActorCounters() == 0);
    assert(RequestMarkedSecondaryActorState() == 0);
    assert(TransitionMarkedSecondaryActors() == 0);
    assert(!memcmp(actors, expected, count * sizeof(*actors)));
    assert(!memcmp(nodes, saved, sizeof(nodes)));
    assert(g_SecondaryMaster->first == nodes && g_SecondaryMaster->last == nodes + count - 1 && g_SecondaryMaster->count == count);
    free(expected); free(actors); free(g_SecondaryMaster);
    return 0;
}
