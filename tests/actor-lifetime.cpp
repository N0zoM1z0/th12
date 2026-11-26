#include "SecondaryActorLifetime.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>

SecondaryMasterView *g_SecondaryMaster;
float g_AnimationTimeScale = 1.0f;
RenderBatchView *g_RenderBatch;
SecondaryActorReferencesView *g_SecondaryActorReferences;

// Only the still-unreconstructed game-global virtual services are fixtures.
int SecondaryActorConstructionView::ExecuteInstruction() { abort(); return 0; }
int SecondaryActorConstructionView::ReadGlobalInt(int) { abort(); return 0; }
int *SecondaryActorConstructionView::GlobalIntPointer(int) { abort(); return 0; }
float SecondaryActorConstructionView::ReadGlobalFloat(int) { abort(); return 0; }
float *SecondaryActorConstructionView::GlobalFloatPointer(int) { abort(); return 0; }

static void InitializeBlock(VmBindingBlockView *block)
{
    memset(block, 0, sizeof(*block));
    block->count = 3;
    block->unknown004 = 0xfacecafe;
    block->ids = static_cast<unsigned int *>(malloc(12));
    block->storage00c = malloc(16);
    block->storage010 = malloc(16);
    block->storage014 = malloc(16);
    assert(block->ids && block->storage00c && block->storage010 && block->storage014);
    block->ids[0] = 43; block->ids[1] = 0; block->ids[2] = 44;
}

static SecondaryActorConstructionView *MakeActor()
{
    void *storage = ::operator new(sizeof(SecondaryActorConstructionView));
    memset(storage, 0xa5, sizeof(SecondaryActorConstructionView));
    return new (storage) SecondaryActorConstructionView("Missing");
}

int main()
{
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(
        calloc(1, sizeof(AnimationBindingListsView)));
    assert(lists);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    AnimationBindingVmView vm[7];
    memset(vm, 0, sizeof(vm));
    for (int i = 0; i < 7; ++i) vm[i].id = 41 + i;
    AnimationBindingNodeView first = { &vm[0], 0 }, second = { &vm[1], 0 },
        binding = { &vm[2], 0 }, sentinel = { &vm[3], 0 },
        child = { &vm[4], 0 }, blocked = { &vm[5], 0 }, bindingChild = { &vm[6], 0 };
    first.next = &binding; second.next = &sentinel;
    lists->first = &first; lists->second = &second;
    vm[0].related = &child;
    vm[1].related = &blocked; vm[1].marker018 = &vm[1];
    vm[2].related = &bindingChild;

    // Explicit block destruction retains its storage and skips the final ID.
    union BlockStorage { double alignment; unsigned char bytes[32]; } bytes;
    memset(bytes.bytes, 0xa5, sizeof(bytes.bytes));
    VmBindingBlockView *block = new (bytes.bytes) VmBindingBlockView;
    InitializeBlock(block);
    block->~VmBindingBlockView();
    assert(vm[2].flags == 0x10000000 && vm[6].flags == 0x10000000 && vm[3].flags == 0);
    unsigned int word;
    memcpy(&word, bytes.bytes, 4); assert(word == 3);
    memcpy(&word, bytes.bytes + 4, 4); assert(word == 0xfacecafe);
    for (int offset = 8; offset < 24; offset += 4)
    { memcpy(&word, bytes.bytes + offset, 4); assert(word == 0); }
    assert(bytes.bytes[24] == 0xa5);

    SecondaryProgramView program;
    SecondaryMasterView master;
    master.program = &program;
    SecondaryActorConstructionView *a = MakeActor(), *b = MakeActor(), *c = MakeActor();
    a->state.node.next = &b->state.node;
    b->state.node.previous = &a->state.node; b->state.node.next = &c->state.node;
    c->state.node.previous = &b->state.node;
    master.first = reinterpret_cast<SecondaryMasterActorNodeView *>(&a->state.node);
    master.last = reinterpret_cast<SecondaryMasterActorNodeView *>(&c->state.node);
    master.count = 3;
    DetachSecondaryActor(a);
    assert(master.count == 2 && master.first == reinterpret_cast<SecondaryMasterActorNodeView *>(&b->state.node));
    assert(a->state.node.next == 0 && a->state.node.previous == 0 && b->state.node.previous == 0);
    a->state.node.next = &b->state.node; b->state.node.previous = &a->state.node;
    master.first = reinterpret_cast<SecondaryMasterActorNodeView *>(&a->state.node); master.count = 3;

    g_SecondaryActorReferences = static_cast<SecondaryActorReferencesView *>(
        calloc(1, sizeof(SecondaryActorReferencesView)));
    assert(g_SecondaryActorReferences);
    g_SecondaryActorReferences->tracked = b; g_SecondaryActorReferences->trackingLocked = 1;
    g_SecondaryActorReferences->records[0].actor = b;
    g_SecondaryActorReferences->records[255].actor = b;
    g_SecondaryActorReferences->records[22].actor = a;
    b->state.flags |= 0x400000; b->state.index = 0;
    master.slot01c = reinterpret_cast<SecondaryActorDeleteView *>(b);
    for (int i = 0; i < 16; ++i) b->state.animationIds[i] = 0;
    b->state.animationIds[0] = 41; b->state.animationIds[15] = 42;
    vm[0].flags = 0x20; vm[1].flags = 0x80; vm[2].flags = 4;
    vm[4].flags = 0x40; vm[5].flags = 0; vm[6].flags = 8;
    b->state.mesh = new VmBindingBlockView;
    InitializeBlock(b->state.mesh);
    SecondaryThread *t0 = new SecondaryThread, *t1 = new SecondaryThread;
    t0->vm = new SecondaryVm; t1->vm = new SecondaryVm;
    t0->next = t1; t1->next = 0;
    b->threads.next = t0;
    SecondaryManager *base = b;
    delete base;
    assert(master.count == 2 && master.slot01c == 0);
    assert(a->state.node.next == &c->state.node && c->state.node.previous == &a->state.node);
    assert(vm[0].flags == 0x10000020 && vm[1].flags == 0x10000080);
    assert(vm[4].flags == 0x10000040 && vm[5].flags == 0);
    assert(vm[2].flags == 0x10000004 && vm[6].flags == 0x10000008 && vm[3].flags == 0);
    assert(g_SecondaryActorReferences->tracked == 0 && g_SecondaryActorReferences->trackingLocked == 0);
    assert(g_SecondaryActorReferences->records[0].actor == 0 && g_SecondaryActorReferences->records[255].actor == 0);
    assert(g_SecondaryActorReferences->records[22].actor == a);
    g_SecondaryActorReferences->tracked = a; g_SecondaryActorReferences->trackingLocked = 1;
    delete c;
    assert(master.count == 1 && master.last == reinterpret_cast<SecondaryMasterActorNodeView *>(&a->state.node));
    assert(g_SecondaryActorReferences->tracked == a && g_SecondaryActorReferences->trackingLocked == 1);
    delete a;
    assert(master.count == 0 && master.first == 0 && master.last == 0);
    assert(g_SecondaryActorReferences->tracked == 0 && g_SecondaryActorReferences->records[22].actor == 0);
    assert(master.program == &program);
    free(g_SecondaryActorReferences);
    free(lists);
    return 0;
}
