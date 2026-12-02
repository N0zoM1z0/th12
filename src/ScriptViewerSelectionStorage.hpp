#pragma once
#include "MenuSelection.hpp"

// Constructor-bearing storage for the established physical selection view.
// Reusing its fields does not establish original nominal inheritance.
struct ScriptViewerSelectionStorage : MenuSelectionView
{
    ScriptViewerSelectionStorage()
    {
        wrapEnabled=1;
        depth=0;
        position.current=0;
        excludedCount=0;
        position.count=999;
    }
};
typedef char ScriptViewerSelectionStorageLayout[(
    sizeof(ScriptViewerSelectionStorage)==sizeof(MenuSelectionView) &&
    offsetof(ScriptViewerSelectionStorage,depth)==0x8c &&
    offsetof(ScriptViewerSelectionStorage,wrapEnabled)==0xd0)?1:-1];
