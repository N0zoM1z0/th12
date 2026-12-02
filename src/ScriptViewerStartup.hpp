#pragma once
#include "MenuSelection.hpp"

// Startup projection only; native40EDF0 allocates790h for the enclosing owner.
struct ScriptViewerStartupView
{
    unsigned char unknown000[0x30];
    int state;
    const char **scriptNames;
    unsigned char unknown038[0x114-0x38];
    MenuSelectionView files,entries;
};
typedef char ScriptViewerStartupLayout[(
    offsetof(ScriptViewerStartupView,state)==0x30 &&
    offsetof(ScriptViewerStartupView,scriptNames)==0x34 &&
    offsetof(ScriptViewerStartupView,files)==0x114 &&
    offsetof(ScriptViewerStartupView,entries)==0x1ec &&
    sizeof(ScriptViewerStartupView)==0x2c4)?1:-1];

extern ScriptViewerStartupView *g_ScriptViewer;
int __cdecl InitializeScriptViewerManagers();
int __cdecl LoadScriptViewerManagers();
