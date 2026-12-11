#pragma once
#include "MenuSelection.hpp"
#include "SecondaryScriptCore.hpp"
#include <stddef.h>

// Observed drawing projection of the separate Spt Test owner. The rest of
// its lifetime and allocation are not established by this drawing routine.
struct ScriptTestDrawingView
{
    unsigned char unknown000[0x30];
    int state;
    char **scriptNames;
    int scriptNameCount;
    MenuSelectionView folders, files, entries;
    float x, y;
    unsigned char unknown2cc[0x2d8 - 0x2cc];
    SecondaryProgramView *program;
};
typedef char ScriptTestDrawingLayout[(
    offsetof(ScriptTestDrawingView, state) == 0x30 &&
    offsetof(ScriptTestDrawingView, files) == 0x114 &&
    offsetof(ScriptTestDrawingView, entries) == 0x1ec &&
    offsetof(ScriptTestDrawingView, x) == 0x2c4 &&
    offsetof(ScriptTestDrawingView, y) == 0x2c8 &&
    offsetof(ScriptTestDrawingView, program) == 0x2d8) ? 1 : -1];

int __stdcall DrawScriptTest(ScriptTestDrawingView *viewer);
