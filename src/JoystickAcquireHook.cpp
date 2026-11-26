#include "JoystickInput.hpp"

// The observed retry hook at 004654B0 is RET-only.
void __cdecl InputAcquireHook(const char *format, ...) {}
