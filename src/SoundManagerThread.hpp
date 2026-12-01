#pragma once
#include <windows.h>

// Native callback has no consumed formal, no status result and plain RET.
// Its address is explicitly converted at the Win32 CreateThread boundary.
void WINAPI SoundManagerThread();
