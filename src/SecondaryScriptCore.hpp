#pragma once
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// Reviewed physical VM/manager/program extents. Storage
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
    SecondaryVm() { stack.top = 0; stack.frame = 0; }
};
struct SecondaryThread
{
    SecondaryVm *vm;
    SecondaryThread *next, *previous;
};
struct SecondaryManager
{
    virtual int ExecuteInstruction();
    virtual int ReadGlobalInt(int reference);
    virtual int *GlobalIntPointer(int reference);
    virtual float ReadGlobalFloat(int reference);
    virtual float *GlobalFloatPointer(int reference);
    virtual ~SecondaryManager();
    int Initialize(SecondaryProgramView *source, const char *name);
    int Select(SecondaryProgramView *source, const char *name);
    SecondaryVm *current;
    SecondaryVm main;
    SecondaryProgramView *program;
    SecondaryThread threads;
};

inline SecondaryManager::~SecondaryManager()
{
    SecondaryThread *node = threads.next;
    while (node)
    {
        SecondaryThread *next = node->next;
        delete node->vm;
        delete node;
        node = next;
    }
}
struct SecondarySubroutine
{
    const char *name;
    unsigned char *body;
};
struct SecondaryProgramView
{
    SecondaryProgramView();
    ~SecondaryProgramView();
    virtual int Install(void *data);
    virtual int ProcessExtension(void *data);
    int fileCount, subroutineCount;
    void *files[32];
    SecondarySubroutine *subroutines;
    unsigned char unknown090[0x1000];
    unsigned int unknown1090, unknown1094;
};

inline SecondaryProgramView::SecondaryProgramView() : unknown1090(0), unknown1094(0)
{
    // Native clears the whole base prefix, including its just-installed vptr.
    memset(this, 0, sizeof(*this));
}

inline SecondaryProgramView::~SecondaryProgramView()
{
    if (subroutines)
    {
        free(subroutines);
        subroutines = 0;
    }
}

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
typedef char SecondaryProgramFilesOffset[(offsetof(SecondaryProgramView, files) == 0x0c) ? 1 : -1];
typedef char SecondaryProgramSize[(sizeof(SecondaryProgramView) == 0x1098) ? 1 : -1];

SecondaryThread *__stdcall FindSecondaryThread(SecondaryManager *self, int id);
void __stdcall StopSecondaryThreads(SecondaryManager *self);
SecondaryInstruction *__stdcall FindSecondarySubroutine(SecondaryProgramView *self, const char *name);
int __stdcall BeginSecondaryStackFrame(SecondaryStack *self, int bytes);
int __stdcall EndSecondaryStackFrame(SecondaryStack *self);
void __stdcall ReleaseSecondaryAuxiliaryThreads(SecondaryManager *self);
void __stdcall ResetSecondaryMainThread(SecondaryManager *self);
int __stdcall PushSecondaryValue(SecondaryStack *self, char type, const void *value);
int __stdcall PopSecondaryValue(SecondaryStack *self, char requested, void *output);
