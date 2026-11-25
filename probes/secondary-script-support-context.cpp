#include "SecondaryScriptCore.hpp"

// Dynamic independent inputs retain the five reviewed helper entries without
// importing an interpreter, virtual implementations or original game storage.
extern "C" int __stdcall SecondaryScriptSupportProbe(SecondaryManager *manager,
    SecondaryProgramView *program, SecondaryStack *stack, const char *name,
    int value, int operation)
{
    switch (operation)
    {
    case 0: return reinterpret_cast<int>(FindSecondaryThread(manager, value));
    case 1: StopSecondaryThreads(manager); return 0;
    case 2: return reinterpret_cast<int>(FindSecondarySubroutine(program, name));
    case 3: return BeginSecondaryStackFrame(stack, value);
    case 4: return EndSecondaryStackFrame(stack);
    }
    return 0;
}
