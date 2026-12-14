#pragma once
#include "MenuPrimary.hpp"
#include <stddef.h>

// Complete storage used by the observed selection helpers. The enclosing
// menu's allocation size and original nominal class remain open.
struct MenuSelectionView
{
    SecondaryDebugSelectionView position;
    int savedCurrent[16], savedCount[16];
    int depth;
    int excluded[16];
    int wrapEnabled, excludedCount;

    void SetCount(int count);
};
typedef char MenuSelectionSize[(sizeof(MenuSelectionView) == 0xd8) ? 1 : -1];
typedef char MenuSelectionDepth[(offsetof(MenuSelectionView, depth) == 0x8c) ? 1 : -1];
typedef char MenuSelectionExcluded[(offsetof(MenuSelectionView, excluded) == 0x90 &&
    offsetof(MenuSelectionView, excludedCount) == 0xd4) ? 1 : -1];
void __stdcall PushMenuSelection(MenuSelectionView *);
void __stdcall PopMenuSelection(MenuSelectionView *);
int __stdcall MoveMenuSelection(MenuSelectionView *, int amount);
