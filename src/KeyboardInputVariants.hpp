#pragma once
#include "InputBackend.hpp"
#include <stddef.h>

// Native indexed state slots use a 148h stride. Only the existing 130h
// repeat/edge state projection is understood; the adjacent tail is opaque.
struct IndexedInputStateSlotView
{
    InputStateView state;
    unsigned char unknown130[0x18];
};
typedef char IndexedInputStateStride[(sizeof(IndexedInputStateSlotView)==0x148)?1:-1];

unsigned int __stdcall PollIndexedKeyboardInput(int index);
unsigned int __cdecl ReadCombinedInputButtons();
