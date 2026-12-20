#include "SecondaryScriptValues.hpp"
#include <assert.h>
#include <string.h>

// A synthetic polymorphic receiver provides real VC9 thiscall vtable entries.
// These methods are test inputs, not reconstructed game-global operations.
struct GlobalFixture : SecondaryGlobalInterface
{
    virtual void UnknownSlotZero() { assert(false); }
    virtual int ReadGlobalInt(int reference)
    { slot = 1; lastReference = reference; return integer; }
    virtual int *GlobalIntPointer(int reference)
    { slot = 2; lastReference = reference; return &integer; }
    virtual float ReadGlobalFloat(int reference)
    { slot = 3; lastReference = reference; return real; }
    virtual float *GlobalFloatPointer(int reference)
    { slot = 4; lastReference = reference; return &real; }
    int slot, lastReference, integer;
    float real;
};

struct InstructionFixture
{
    SecondaryInstruction header;
    SecondaryValue values[16];
};

static void PushInteger(SecondaryVm *vm, int integer)
{
    SecondaryValue value;
    value.integer = integer;
    assert(PushSecondaryValue(&vm->stack, 'i', &value) == 0);
}

static void PushFloat(SecondaryVm *vm, float real)
{
    SecondaryValue value;
    value.real = real;
    assert(PushSecondaryValue(&vm->stack, 'f', &value) == 0);
}

int main()
{
    SecondaryVm vm;
    InstructionFixture instruction;
    GlobalFixture globals;
    memset(&vm, 0, sizeof(vm));
    memset(&instruction, 0, sizeof(instruction));
    vm.instruction = &instruction.header;
    vm.owner = reinterpret_cast<SecondaryManager *>(&globals);
    globals.slot = 0;
    globals.lastReference = 0;
    globals.integer = 91;
    globals.real = 6.25f;
    vm.stack.frame = 32;
    *reinterpret_cast<int *>(vm.stack.data + 40) = -123;
    *reinterpret_cast<float *>(vm.stack.data + 44) = 4.5f;

    assert(ReadSecondaryIntReference(&vm, 8) == -123);
    assert(ReadSecondaryFloatReference(&vm, 12.75f) == 4.5f);
    assert(ReadSecondaryIntReference(&vm, -1) == -1);
    assert(ReadSecondaryFloatReference(&vm, -1.0f) == -1.0f);
    assert(vm.stack.top == 0 && globals.slot == 0);
    assert(ReadSecondaryIntReference(&vm, -2) == 91);
    assert(globals.slot == 1 && globals.lastReference == -2);
    assert(ReadSecondaryFloatReference(&vm, -2.75f) == 6.25f);
    assert(globals.slot == 3 && globals.lastReference == -2);

    PushFloat(&vm, -3.75f);
    assert(ReadSecondaryIntReference(&vm, -1) == -3);
    PushInteger(&vm, -17);
    assert(ReadSecondaryFloatReference(&vm, -1.0f) == -17.0f);
    assert(vm.stack.top == 0);

    instruction.values[2].integer = 57;
    assert(ReadSecondaryIntArgument(&vm, 2) == 57);
    instruction.values[2].real = 8.5f;
    assert(ReadSecondaryFloatArgument(&vm, 2) == 8.5f);
    assert(SecondaryIntDestination(&vm) == 0);
    assert(SecondaryFloatDestination(&vm, 2) == 0);

    instruction.header.references = 1u << 2;
    instruction.values[2].integer = 8;
    assert(ReadSecondaryIntArgument(&vm, 2) == -123);
    instruction.values[2].real = 12.75f;
    assert(ReadSecondaryFloatArgument(&vm, 2) == 4.5f);
    assert(SecondaryFloatDestination(&vm, 2) ==
        reinterpret_cast<float *>(vm.stack.data + 44));
    instruction.values[2].integer = -1;
    assert(ReadSecondaryIntArgument(&vm, 2) == 2);
    PushFloat(&vm, 9.75f);
    assert(ReadSecondaryIntArgument(&vm, 2) == 9);
    instruction.values[2].real = -1.0f;
    SecondaryValue result;
    result.real = ReadSecondaryFloatArgument(&vm, 2);
    assert(result.bits == 2);
    PushInteger(&vm, 33);
    assert(ReadSecondaryFloatArgument(&vm, 2) == 33.0f);

    // Empty typed pops return the raw argument index, not its numeric float.
    // Successful pops use the same result word and leave lower entries intact.
    const int indices[] = {0, 2, 7, 15};
    for (unsigned int i = 0; i < sizeof(indices) / sizeof(indices[0]); ++i)
    {
        const int index = indices[i];
        instruction.values[index].real = -1.0f;
        instruction.header.references = static_cast<unsigned short>(1u << index);
        result.real = ReadSecondaryFloatArgument(&vm, index);
        assert(result.bits == static_cast<unsigned int>(index) && vm.stack.top == 0);
        PushInteger(&vm, 123);
        PushInteger(&vm, 16777217);
        assert(ReadSecondaryFloatArgument(&vm, index) == 16777216.0f && vm.stack.top == 8);
        PushFloat(&vm, -0.0f);
        result.real = ReadSecondaryFloatArgument(&vm, index);
        assert(result.bits == 0x80000000u && vm.stack.top == 8);
        assert(ReadSecondaryIntReference(&vm, -1) == 123 && vm.stack.top == 0);
    }
    instruction.header.references = 1u << 2;
    instruction.values[2].integer = -4;
    assert(ReadSecondaryIntArgument(&vm, 2) == 91);
    assert(globals.slot == 1 && globals.lastReference == -4);
    instruction.values[2].real = -4.75f;
    assert(ReadSecondaryFloatArgument(&vm, 2) == 6.25f);
    assert(globals.slot == 3 && globals.lastReference == -4);

    instruction.header.references |= 1;
    instruction.values[0].integer = 8;
    assert(SecondaryIntDestination(&vm) ==
        reinterpret_cast<int *>(vm.stack.data + 40));
    instruction.values[0].integer = -1;
    assert(SecondaryIntDestination(&vm) == &globals.integer);
    assert(globals.slot == 2 && globals.lastReference == -1);
    instruction.values[2].real = -1.0f;
    assert(SecondaryFloatDestination(&vm, 2) == &globals.real);
    assert(globals.slot == 4 && globals.lastReference == -1);
    assert(vm.stack.top == 0);
    return 0;
}
