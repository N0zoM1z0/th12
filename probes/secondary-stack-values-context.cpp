#include "SecondaryScriptCore.hpp"

// Real type/value inputs retain both generic stack operations independently.
extern "C" int __stdcall SecondaryStackValuesProbe(int pop, SecondaryStack *stack,
    char type, void *value)
{
    if (pop)
        return PopSecondaryValue(stack, type, value);
    return PushSecondaryValue(stack, type, value);
}
