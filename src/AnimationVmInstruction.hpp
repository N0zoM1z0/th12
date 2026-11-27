#pragma once
#include <stddef.h>

union AnimationVmOperand
{
    int integer;
    unsigned int bits;
    float real;
    struct { unsigned short low, high; } halves;
    unsigned char bytes[4];
};

// Variable-length native ANM instruction. Operands follow this eight-byte header.
struct AnimationVmInstruction
{
    short opcode;
    unsigned short byteSize;
    short time;
    unsigned short references;

    AnimationVmOperand *Operands()
    {
        return reinterpret_cast<AnimationVmOperand *>(this + 1);
    }
    const AnimationVmOperand *Operands() const
    {
        return reinterpret_cast<const AnimationVmOperand *>(this + 1);
    }
    AnimationVmInstruction *Next()
    {
        return reinterpret_cast<AnimationVmInstruction *>(
            reinterpret_cast<unsigned char *>(this) + byteSize);
    }
};

typedef char AnimationVmInstructionLayout[
    (sizeof(AnimationVmOperand) == 4 && sizeof(AnimationVmInstruction) == 8 &&
     offsetof(AnimationVmInstruction, byteSize) == 2 &&
     offsetof(AnimationVmInstruction, time) == 4 &&
     offsetof(AnimationVmInstruction, references) == 6) ? 1 : -1];
