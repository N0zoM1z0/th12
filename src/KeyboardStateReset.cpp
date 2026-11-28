#include <Windows.h>

// Clears every key's pressed bit in the thread keyboard state; called once by
// the runtime device setup at 0044F560.
void __cdecl ClearKeyboardStateHighBits()
{
    BYTE keys[256];
    GetKeyboardState(keys);
    for (int index = 0; index < 256; ++index)
        keys[index] &= 0x7f;
    SetKeyboardState(keys);
}
