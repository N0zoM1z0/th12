#pragma once
#include <stddef.h>

// Partial physical views for the reviewed script helpers. Unknown prefixes do
// not establish the full native VM/manager/program allocation or class names.
struct SecondaryInstruction;
struct SecondaryStack
{
    unsigned char data[4096];
    int top, frame;
};
struct SecondaryVm
{
    unsigned int unknown000;
    SecondaryInstruction *instruction;
    unsigned char unknown008[0x1008];
    int id;
};
struct SecondaryThread
{
    SecondaryVm *vm;
    SecondaryThread *next, *previous;
};
struct SecondaryManager
{
    unsigned char unknown000[0x1030];
    SecondaryThread threads;
};
struct SecondarySubroutine
{
    const char *name;
    unsigned char *body;
};
struct SecondaryProgramView
{
    unsigned char unknown000[8];
    int subroutineCount;
    unsigned char unknown00c[0x80];
    SecondarySubroutine *subroutines;
};

typedef char SecondaryStackTopOffset[(offsetof(SecondaryStack, top) == 0x1000) ? 1 : -1];
typedef char SecondaryStackFrameOffset[(offsetof(SecondaryStack, frame) == 0x1004) ? 1 : -1];
typedef char SecondaryVmIdOffset[(offsetof(SecondaryVm, id) == 0x1010) ? 1 : -1];
typedef char SecondaryThreadSize[(sizeof(SecondaryThread) == 12) ? 1 : -1];
typedef char SecondaryManagerThreadOffset[(offsetof(SecondaryManager, threads) == 0x1030) ? 1 : -1];
typedef char SecondarySubroutineSize[(sizeof(SecondarySubroutine) == 8) ? 1 : -1];
typedef char SecondaryProgramTableOffset[(offsetof(SecondaryProgramView, subroutines) == 0x8c) ? 1 : -1];

SecondaryThread *__stdcall FindSecondaryThread(SecondaryManager *self, int id);
void __stdcall StopSecondaryThreads(SecondaryManager *self);
SecondaryInstruction *__stdcall FindSecondarySubroutine(SecondaryProgramView *self, const char *name);
int __stdcall BeginSecondaryStackFrame(SecondaryStack *self, int bytes);
int __stdcall EndSecondaryStackFrame(SecondaryStack *self);
