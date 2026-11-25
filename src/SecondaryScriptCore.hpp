#pragma once
#include <stddef.h>

// Reviewed physical VM/manager extents and a partial program view. Storage
// fields do not establish original nominal classes or virtual implementations.
struct SecondaryInstruction;
struct SecondaryManager;
struct SecondaryProgramView;
union SecondaryValue
{
    unsigned int bits;
    int integer;
    float real;
};
struct SecondaryStack
{
    void *RelativeAddress(int offset);
    unsigned char data[4096];
    int top, frame;
};
struct SecondaryVm
{
    float time;
    SecondaryInstruction *instruction;
    SecondaryStack stack;
    int id;
    SecondaryManager *owner;
    int unknown1018;
    unsigned char difficulty, unknown101d[3];
    unsigned int flags;
};
struct SecondaryThread
{
    SecondaryVm *vm;
    SecondaryThread *next, *previous;
};
struct SecondaryManager
{
    const void *vtable;
    SecondaryVm *current;
    SecondaryVm main;
    SecondaryProgramView *program;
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
typedef char SecondaryVmSize[(sizeof(SecondaryVm) == 0x1024) ? 1 : -1];
typedef char SecondaryVmOwnerOffset[(offsetof(SecondaryVm, owner) == 0x1014) ? 1 : -1];
typedef char SecondaryVmFlagsOffset[(offsetof(SecondaryVm, flags) == 0x1020) ? 1 : -1];
typedef char SecondaryManagerMainOffset[(offsetof(SecondaryManager, main) == 8) ? 1 : -1];
typedef char SecondaryManagerSize[(sizeof(SecondaryManager) == 0x103c) ? 1 : -1];
typedef char SecondaryThreadSize[(sizeof(SecondaryThread) == 12) ? 1 : -1];
typedef char SecondaryManagerThreadOffset[(offsetof(SecondaryManager, threads) == 0x1030) ? 1 : -1];
typedef char SecondarySubroutineSize[(sizeof(SecondarySubroutine) == 8) ? 1 : -1];
typedef char SecondaryProgramTableOffset[(offsetof(SecondaryProgramView, subroutines) == 0x8c) ? 1 : -1];

SecondaryThread *__stdcall FindSecondaryThread(SecondaryManager *self, int id);
void __stdcall StopSecondaryThreads(SecondaryManager *self);
SecondaryInstruction *__stdcall FindSecondarySubroutine(SecondaryProgramView *self, const char *name);
int __stdcall BeginSecondaryStackFrame(SecondaryStack *self, int bytes);
int __stdcall EndSecondaryStackFrame(SecondaryStack *self);
void __stdcall ReleaseSecondaryAuxiliaryThreads(SecondaryManager *self);
void __stdcall ResetSecondaryMainThread(SecondaryManager *self);
int __stdcall PushSecondaryValue(SecondaryStack *self, char type, const void *value);
int __stdcall PopSecondaryValue(SecondaryStack *self, char requested, void *output);
