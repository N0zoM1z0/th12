#pragma once
#include <stddef.h>

// Existing session settings fields at +50h and +54h.
struct SessionSelectionIndexView
{
    unsigned char unknown000[0x50];
    int primarySelection, secondarySelection;
};
typedef char SessionSelectionIndexLayout[(offsetof(SessionSelectionIndexView, primarySelection) == 0x50 && offsetof(SessionSelectionIndexView, secondarySelection) == 0x54) ? 1 : -1];
int __stdcall GetSessionSelectionIndex(const SessionSelectionIndexView *settings);
