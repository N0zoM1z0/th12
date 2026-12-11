#pragma once
#include <stddef.h>

// Observed prefix of the session owner whose singleton is at 004B4528.
struct SessionFileNameListView
{
    unsigned char unknown000[0x34];
    char **names;
    int count;
};
typedef char SessionFileNameListLayout[(offsetof(SessionFileNameListView, names) == 0x34 &&
    offsetof(SessionFileNameListView, count) == 0x38) ? 1 : -1];

void __stdcall ClearSessionFileNameList(SessionFileNameListView *owner);
