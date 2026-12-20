#include "SecondaryScriptCalls.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

namespace
{
struct FixtureProgram : SecondaryProgramView
{
    // Table lookup only; never substitute an executable loader or extension.
    virtual int Install(void *) { abort(); return -1; }
    virtual int ProcessExtension(void *) { abort(); return -1; }
};
struct Packet
{
    SecondaryInstruction instruction;
    unsigned char payload[320];
    void Initialize(int count, int skip = 0, const char *name = "child")
    {
        memset(this, 0, sizeof(*this));
        instruction.arguments = static_cast<unsigned char>(count + skip + 1);
        *reinterpret_cast<int *>(payload) = 16 - skip * 4;
        strcpy(reinterpret_cast<char *>(payload + 4), name);
    }
    void Integer(int slot, char source, char destination, int value)
    {
        int offset = 20 + slot * 8;
        payload[offset] = source; payload[offset + 1] = destination;
        *reinterpret_cast<int *>(payload + offset + 4) = value;
    }
    void Real(int slot, char source, char destination, float value)
    {
        Integer(slot, source, destination, 0);
        *reinterpret_cast<float *>(payload + 24 + slot * 8) = value;
    }
};
struct FixtureManager : SecondaryManager
{
    Packet *replacement;
    int integerCalls, floatCalls;
    FixtureManager() : replacement(0), integerCalls(0), floatCalls(0)
    {
        memset(&main, 0, sizeof(main));
        ResetSecondaryMainThread(this);
        main.difficulty = 0x24;
        program = 0;
    }
    virtual int ReadGlobalInt(int reference)
    {
        assert(reference == -2); ++integerCalls;
        if (replacement) current->instruction = &replacement->instruction;
        return 7;
    }
    virtual float ReadGlobalFloat(int reference)
    {
        assert(reference == -2); ++floatCalls;
        return 2.75f;
    }
};
unsigned int &Word(SecondaryVm &vm, int offset)
{ return *reinterpret_cast<unsigned int *>(vm.stack.data + offset); }
float RealWord(SecondaryVm &vm, int offset)
{ return *reinterpret_cast<float *>(vm.stack.data + offset); }
void InitializeVm(SecondaryVm &vm, FixtureManager &manager, Packet &packet)
{
    memset(&vm, 0xa5, sizeof(vm));
    vm.stack.top = vm.stack.frame = 0;
    vm.owner = &manager;
    vm.instruction = &packet.instruction;
    vm.time = 4.5f;
}
int mode, calls, ids[8];
bool spawned;
}

// Explicit interpreter-boundary fixture. No production interpreter body is
// supplied; it tests only scheduler consumption of results and list mutation.
int __stdcall RunSecondaryScript(SecondaryVm *self, float delta)
{
    assert(delta == 0.5f && self->owner->current == self);
    assert(calls < 8); ids[calls++] = self->id;
    if (mode == 1 && self->id == -1) return 1;
    if (mode == 2 && !spawned && self->id == -1)
    {
        spawned = true;
        StartSecondaryThread(self->owner, 33, 0);
    }
    return self->id == 10;
}

int main()
{
    FixtureProgram program;
    program.subroutines = static_cast<SecondarySubroutine *>(malloc(sizeof(SecondarySubroutine)));
    program.subroutineCount = 1;
    unsigned int body[8] = { 0 };
    program.subroutines[0].name = "child";
    program.subroutines[0].body = reinterpret_cast<unsigned char *>(body);
    SecondaryInstruction *entry = reinterpret_cast<SecondaryInstruction *>(body + 4);
    FixtureManager manager;
    manager.program = &program;
    Packet packet;
    packet.Initialize(4);
    packet.Integer(0, 'i', 'i', -7);
    packet.Integer(1, 'i', 'f', 9);
    packet.Real(2, 'f', 'i', -3.75f);
    packet.Real(3, 'g', 'f', 2.5f);
    SecondaryVm destination;
    InitializeVm(manager.main, manager, packet);
    InitializeVm(destination, manager, packet);
    assert(EnterSecondaryScriptFrame(&destination, &manager.main, 0) == 0);
    assert(destination.instruction == entry && destination.time == 0.0f);
    assert(destination.stack.top == 16 && destination.stack.frame == 0);
    assert(Word(destination, 0) == 0 && Word(destination, 4) == 4);
    assert(Word(destination, 8) == 0 && Word(destination, 12) == 0);
    assert(static_cast<int>(Word(destination, 16)) == -7 && RealWord(destination, 20) == 9.0f);
    assert(static_cast<int>(Word(destination, 24)) == -3 && RealWord(destination, 28) == 2.5f);
    assert(manager.current == &manager.main && destination.flags == 0xa5a5a5a5);

    // An empty transfer still publishes the full frame metadata but must
    // not touch the first argument slot or evaluate its reference bit.
    for (int skip = 0; skip <= 1; ++skip)
    {
        for (int top = 0; top <= 20; top += 20)
        {
            packet.Initialize(0, skip);
            packet.Integer(0, 'i', 'i', -2);
            packet.instruction.references = static_cast<unsigned short>(1u << (skip + 1));
            InitializeVm(manager.main, manager, packet);
            InitializeVm(destination, manager, packet);
            destination.stack.top = top;
            const int firstMetadata = top ? top : 4;
            const unsigned int metadata[] = {
                static_cast<unsigned int>(firstMetadata), top ? 0x40900000u : 0u,
                top ? reinterpret_cast<unsigned int>(&packet.instruction) : 0u
            };
            unsigned char expected[sizeof(destination.stack.data)];
            memcpy(expected, destination.stack.data, sizeof(expected));
            if (!top) memset(expected, 0, sizeof(unsigned int));
            memcpy(expected + firstMetadata, metadata, sizeof(metadata));
            assert(EnterSecondaryScriptFrame(&destination, &manager.main, skip) == 0);
            assert(destination.stack.top == firstMetadata + sizeof(metadata));
            assert(!memcmp(expected, destination.stack.data, sizeof(expected)));
            assert(manager.integerCalls == 0 && manager.floatCalls == 0);
            assert(manager.current == &manager.main && destination.instruction == entry);
        }
    }

    // Tags remain byte-addressed even when a format length is not word aligned.
    // Each value is read from the aligned word selected by the advancing index.
    const int lengths[] = {12, 13, 14, 16, 17, 18, 20, 21, 22};
    for (unsigned int trial = 0; trial < sizeof(lengths) / sizeof(lengths[0]); ++trial)
    {
        for (int skip = 0; skip <= 1; ++skip)
        {
            packet.Initialize(2, skip);
            int length = lengths[trial];
            memcpy(packet.payload, &length, sizeof(length));
            int offset = length + 4 + skip * 4;
            packet.payload[offset] = 'i'; packet.payload[offset + 1] = 'f';
            int integer = -37;
            memcpy(packet.payload + ((offset + 4) & ~3), &integer, sizeof(integer));
            packet.payload[offset + 8] = 'g'; packet.payload[offset + 9] = 'i';
            float real = -3.75f;
            memcpy(packet.payload + ((offset + 12) & ~3), &real, sizeof(real));
            InitializeVm(manager.main, manager, packet);
            InitializeVm(destination, manager, packet);
            assert(EnterSecondaryScriptFrame(&destination, &manager.main, skip) == 0);
            assert(RealWord(destination, 16) == -37.0f);
            assert(static_cast<int>(Word(destination, 20)) == -3);
            assert(destination.stack.top == 16 && destination.instruction == entry);
            assert(Word(destination, 24) == 0xa5a5a5a5u && manager.current == &manager.main);
        }
    }

    // The native x86 bit selection masks the count even beyond 31. Test
    // the first, last and wrapped reference positions with both source types.
    const unsigned short masks[] = {0, 0x8003, 0x5555, 0xffff};
    for (unsigned int trial = 0; trial < sizeof(masks) / sizeof(masks[0]); ++trial)
    {
        packet.Initialize(34);
        packet.instruction.references = masks[trial];
        int expectedIntegerCalls = 0, expectedFloatCalls = 0;
        for (int i = 1; i <= 34; ++i)
        {
            if (i & 1) packet.Integer(i - 1, 'i', 'i', -2);
            else packet.Real(i - 1, 'g', 'i', -2.0f);
            if (masks[trial] & (1u << (i & 31)))
            {
                if (i & 1) ++expectedIntegerCalls;
                else ++expectedFloatCalls;
            }
        }
        manager.integerCalls = manager.floatCalls = 0;
        InitializeVm(manager.main, manager, packet);
        InitializeVm(destination, manager, packet);
        assert(EnterSecondaryScriptFrame(&destination, &manager.main, 0) == 0);
        for (int i = 1; i <= 34; ++i)
        {
            const bool reference = (masks[trial] & (1u << (i & 31))) != 0;
            const int expected = reference ? ((i & 1) ? 7 : 2) : -2;
            assert(static_cast<int>(Word(destination, 16 + (i - 1) * 4)) == expected);
        }
        assert(manager.integerCalls == expectedIntegerCalls && manager.floatCalls == expectedFloatCalls);
        assert(destination.stack.top == 16 && Word(destination, 16 + 34 * 4) == 0xa5a5a5a5u);
        assert(manager.current == &manager.main && destination.instruction == entry);
    }
    manager.integerCalls = manager.floatCalls = 0;

    // Nested calls retain three metadata words before their argument area.
    packet.Initialize(1); packet.Integer(0, 'i', 'i', 42);
    InitializeVm(destination, manager, packet);
    destination.stack.top = 20; Word(destination, 16) = 0x11223344;
    assert(EnterSecondaryScriptFrame(&destination, &manager.main, 0) == 0);
    assert(destination.stack.top == 32 && Word(destination, 16) == 0x11223344);
    assert(Word(destination, 20) == 20 && RealWord(destination, 24) == 4.5f);
    assert(Word(destination, 28) == reinterpret_cast<unsigned int>(&packet.instruction));
    assert(Word(destination, 32) == 42);

    packet.Initialize(1, 1); packet.Integer(0, 'i', 'f', 0);
    packet.instruction.references = 4;
    InitializeVm(manager.main, manager, packet);
    manager.main.stack.frame = 64; Word(manager.main, 64) = 11;
    InitializeVm(destination, manager, packet);
    assert(EnterSecondaryScriptFrame(&destination, &manager.main, 1) == 0);
    assert(RealWord(destination, 16) == 11.0f);

    // The virtual read can change the caller's instruction. The destination
    // tag and the next loop test both use the live replacement packet.
    Packet replacement;
    for (int extend = 0; extend <= 1; ++extend)
    {
        packet.Initialize(extend ? 1 : 2);
        packet.Integer(0, 'i', 'i', -2);
        packet.Integer(1, 'i', 'i', 89);
        packet.instruction.references = 2;
        replacement.Initialize(extend ? 2 : 0);
        replacement.Integer(0, 'i', 'f', -2);
        replacement.Integer(1, 'i', 'i', -53);
        manager.replacement = &replacement;
        manager.integerCalls = 0;
        InitializeVm(manager.main, manager, packet);
        InitializeVm(destination, manager, packet);
        assert(EnterSecondaryScriptFrame(&destination, &manager.main, 0) == 0);
        assert(RealWord(destination, 16) == 7.0f && manager.integerCalls == 1);
        assert(Word(destination, 20) == (extend ? static_cast<unsigned int>(-53) : 0xa5a5a5a5u));
        assert(Word(destination, 24) == 0xa5a5a5a5u && destination.stack.top == 16);
        assert(manager.current == &manager.main && destination.instruction == entry);
    }
    manager.replacement = 0;
    packet.Initialize(1); packet.Real(0, 'g', 'i', -2.0f); packet.instruction.references = 2;
    InitializeVm(manager.main, manager, packet); InitializeVm(destination, manager, packet);
    assert(EnterSecondaryScriptFrame(&destination, &manager.main, 0) == 0);
    assert(Word(destination, 16) == 2 && manager.floatCalls == 1);

    // A same-VM typed reference pops the caller stack before TH12 captures its
    // previous-top metadata; savedTop and previousTop are deliberately distinct.
    packet.Initialize(1); packet.Integer(0, 'i', 'i', -1); packet.instruction.references = 2;
    InitializeVm(manager.main, manager, packet);
    manager.main.stack.top = 20;
    Word(manager.main, 8) = 0x55; Word(manager.main, 12) = 'i'; Word(manager.main, 16) = 31;
    assert(EnterSecondaryScriptFrame(&manager.main, &manager.main, 0) == 0);
    assert(manager.main.stack.top == 32 && Word(manager.main, 16) == 0x55);
    assert(Word(manager.main, 20) == 12 && Word(manager.main, 32) == 31);

    packet.Initialize(0);
    InitializeVm(manager.main, manager, packet); InitializeVm(destination, manager, packet);
    destination.stack.top = 4092; Word(destination, 4088) = 0x12345678;
    assert(EnterSecondaryScriptFrame(&destination, &manager.main, 0) == 0);
    assert(destination.stack.top == 4092 && Word(destination, 4088) == 0x12345678);
    packet.Initialize(0, 0, "missing");
    InitializeVm(manager.main, manager, packet); InitializeVm(destination, manager, packet);
    assert(EnterSecondaryScriptFrame(&destination, &manager.main, 0) == -1);
    assert(destination.instruction == 0 && destination.time == 0.0f);
    assert(manager.main.instruction == 0 && manager.current == &destination);

    // The final metadata word uses a common publication, but each preceding
    // push retains its own capacity test. Exercise all four boundary tops.
    packet.Initialize(0);
    const int boundaryTops[] = {4080, 4084, 4088, 4092};
    for (unsigned int i = 0; i < sizeof(boundaryTops) / sizeof(boundaryTops[0]); ++i)
    {
        InitializeVm(manager.main, manager, packet);
        InitializeVm(destination, manager, packet);
        // The preceding failed call intentionally leaves the destination current.
        manager.current = &manager.main;
        int top = boundaryTops[i];
        destination.stack.top = top;
        Word(destination, top - 4) = 0x11223344u;
        assert(EnterSecondaryScriptFrame(&destination, &manager.main, 0) == 0);
        assert(destination.stack.top == 4092 && destination.instruction == entry);
        assert(Word(destination, top - 4) == 0x11223344u);
        if (top < 4092) assert(Word(destination, top) == static_cast<unsigned int>(top));
        if (top < 4088) assert(RealWord(destination, top + 4) == 4.5f);
        if (top < 4084) assert(Word(destination, top + 8) == reinterpret_cast<unsigned int>(&packet.instruction));
        assert(Word(destination, 4092) == 0xa5a5a5a5u);
        assert(manager.current == &manager.main);
    }

    // Actual allocation, difficulty inheritance, head insertion and cleanup.
    packet.Initialize(0);
    InitializeVm(manager.main, manager, packet);
    manager.main.difficulty = 0x24; manager.main.id = -1; manager.current = &manager.main;
    StartSecondaryThread(&manager, 11, 0);
    SecondaryThread *tail = manager.threads.next;
    StartSecondaryThread(&manager, 10, 0);
    SecondaryThread *head = manager.threads.next;
    assert(head->next == tail && tail->previous == head && head->previous == &manager.threads);
    assert(head->vm->owner == &manager && head->vm->id == 10 && head->vm->difficulty == 0x24);
    assert(head->vm->instruction == entry && head->vm->stack.top == 16 && head->vm->stack.frame == 0);
    mode = calls = 0;
    assert(UpdateSecondaryScripts(&manager, 0.5f) == 0);
    assert(calls == 3 && ids[0] == -1 && ids[1] == 10 && ids[2] == 11);
    assert(manager.threads.next == tail && tail->previous == &manager.threads);
    assert(manager.current == &manager.main);
    mode = 1; calls = 0;
    assert(UpdateSecondaryScripts(&manager, 0.5f) == -1);
    assert(calls == 1 && manager.threads.next == tail);
    ReleaseSecondaryAuxiliaryThreads(&manager); ResetSecondaryMainThread(&manager);

    InitializeVm(manager.main, manager, packet); manager.main.id = -1;
    manager.main.difficulty = 0x24;
    mode = 2; calls = 0; spawned = false;
    assert(UpdateSecondaryScripts(&manager, 0.5f) == 0);
    assert(calls == 1 && manager.threads.next->vm->id == 33);
    mode = 0; calls = 0;
    assert(UpdateSecondaryScripts(&manager, 0.5f) == 0 && calls == 2);
    ReleaseSecondaryAuxiliaryThreads(&manager); ResetSecondaryMainThread(&manager);
    packet.Initialize(0, 0, "missing");
    InitializeVm(manager.main, manager, packet);
    StartSecondaryThread(&manager, 44, 0);
    assert(manager.threads.next && manager.threads.next->vm->id == 44);
    assert(manager.threads.next->vm->instruction == 0 && manager.main.instruction == 0);
    assert(manager.current == manager.threads.next->vm);
    ReleaseSecondaryAuxiliaryThreads(&manager); ResetSecondaryMainThread(&manager);
    int evaluated = 0;
    TraceSecondaryScript(++evaluated, 1.0);
    assert(evaluated == 1);
    return 0;
}
