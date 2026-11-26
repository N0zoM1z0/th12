#include "SecondaryActorLifetime.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>

SecondaryMasterView *g_SecondaryMaster;
float g_AnimationTimeScale = 1.0f;
RenderBatchView *g_RenderBatch;
SecondaryActorReferencesView *g_SecondaryActorReferences;

// Explicit game-global service fixtures; construction must not call them.
int SecondaryActorConstructionView::ExecuteInstruction() { abort(); return 0; }
int SecondaryActorConstructionView::ReadGlobalInt(int) { abort(); return 0; }
int *SecondaryActorConstructionView::GlobalIntPointer(int) { abort(); return 0; }
float SecondaryActorConstructionView::ReadGlobalFloat(int) { abort(); return 0; }
float *SecondaryActorConstructionView::GlobalFloatPointer(int) { abort(); return 0; }

static void StateExample()
{
    union Storage { double alignment; unsigned char bytes[0x1774]; } storage;
    unsigned char expected[0x1774];
    memset(storage.bytes, 0xa5, sizeof(storage.bytes));
    memset(expected, 0xa5, sizeof(expected));
    const int flagOffsets[] = { 0x27c, 0x2cc, 0x318, 0x354, 0x390, 0x3cc,
        0x408, 0x444, 0x480, 0x16a0, 0x16b4 };
    for (int i = 0; i < 11; ++i) expected[flagOffsets[i]] = 0xa4;
    for (int i = 0; i < 8; ++i)
    {
        memset(expected + 0x48c + i * 0x214, 0, 0x214);
        memset(expected + 0x48c + i * 0x214 + 0x208, 0xff, 4);
    }
    new (storage.bytes) SecondaryActorConstructionState;
    assert(memcmp(storage.bytes, expected, sizeof(expected)) == 0);
}

static void ActorExample(const char *name, SecondaryInstruction *instruction)
{
    union Storage { double alignment; unsigned char bytes[0x27b8]; } storage;
    memset(storage.bytes, 0xa5, sizeof(storage.bytes));
    SecondaryActorConstructionView *actor = new (storage.bytes) SecondaryActorConstructionView(name);
    assert(actor->unknown103c == 0 && actor->unknown27b4 == 0xa5a5a5a5);
    assert(actor->program == g_SecondaryMaster->program);
    assert(actor->current == &actor->main && actor->main.instruction == instruction);
    assert(actor->main.owner == actor && actor->main.id == -1 && actor->main.unknown1018 == 0);
    assert(actor->main.time == 0 && actor->main.flags == 0xa5a5a5a4);
    assert(actor->main.difficulty == 0xa5 && actor->main.stack.data[0] == 0xa5);
    assert(actor->main.stack.top == 0 && actor->main.stack.frame == 0);
    assert(actor->threads.vm == &actor->main && actor->threads.next == 0 && actor->threads.previous == 0);
    SecondaryActorConstructionState &s = actor->state;
    assert(s.owner == actor && s.node.actor == actor && s.node.next == 0 && s.node.previous == 0);
    assert(s.enabled == 1 && s.unknown168c == -1 && s.index == -1);
    assert(s.extentX == 24 && s.extentY == 24 && s.extentZ == 24 && s.unknown0dc == 24);
    assert(s.effect.width == 32 && s.effect.height == 32 && s.effect.id == 0);
    assert(s.frame.previous == -1 && s.frame.current == 0 && s.frame.fraction == 0);
    assert(s.frame.flags == 1 && s.frame.scale == &g_AnimationTimeScale);
    assert(s.timer1690.previous == -1 && s.timer1690.flags == 1);
    assert(s.timer16a4.previous == -1 && s.timer16a4.flags == 1);
    assert(s.localTween.time.flags == 0 && s.offsetTween.time.scale == 0);
    for (int i = 0; i < 6; ++i) assert(s.pairTweens[i].time.flags == 0);
    for (int i = 0; i < 8; ++i)
    {
        assert(s.records[i].sentinel == 0); // The later full clear erased -1.
        assert(s.slots[i].lifeThreshold == -1 && s.slots[i].frameLimit == -1);
        assert(s.slots[i].lifeScript == 0 && s.slots[i].frameScript == 0);
    }
    for (int i = 0; i < 16; ++i)
        assert(s.animationIds[i] == 0 && s.values1e0[i] == 0xffffffff);
    assert(s.counter.value == 0 && s.counter.flags == 0 && s.flags == 0);
    g_SecondaryMaster->first = reinterpret_cast<SecondaryMasterActorNodeView *>(&s.node);
    g_SecondaryMaster->last = g_SecondaryMaster->first;
    g_SecondaryMaster->count = 1;
    actor->~SecondaryActorConstructionView();
    assert(g_SecondaryMaster->count == 0 && g_SecondaryMaster->first == 0 && g_SecondaryMaster->last == 0);
    for (int i = 0; i < 16; ++i)
    {
        unsigned int word;
        memcpy(&word, storage.bytes + 0x1120 + i * 4, 4); assert(word == 0);
        memcpy(&word, storage.bytes + 0x1220 + i * 4, 4); assert(word == 0xffffffff);
    }
}

int main()
{
    StateExample();
    SecondaryProgramView program;
    unsigned char body[64] = { 0 };
    program.subroutines = static_cast<SecondarySubroutine *>(malloc(sizeof(SecondarySubroutine)));
    assert(program.subroutines != 0);
    program.subroutineCount = 1;
    program.subroutines[0].name = "Entry";
    program.subroutines[0].body = body;
    SecondaryMasterView master;
    master.program = &program;
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(
        calloc(1, sizeof(AnimationBindingListsView)));
    assert(lists != 0);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    ActorExample("Entry", reinterpret_cast<SecondaryInstruction *>(body + 16));
    ActorExample("Missing", 0);
    assert(master.program == &program);
    free(lists);
    return 0;
}
