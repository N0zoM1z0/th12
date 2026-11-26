#include "SecondaryScriptCalls.hpp"

// Native 00466EA0 is RET-only. Preserve evaluation of variadic call arguments.
void __cdecl TraceSecondaryScript(...) {}
