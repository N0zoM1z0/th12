#pragma once
#include "MenuSelection.hpp"

void __stdcall EnableMenuSelectionWrap(MenuSelectionView *selection);
int __stdcall MoveMenuSelectionPrevious(MenuSelectionView *selection);
int __stdcall MoveMenuSelectionNext(MenuSelectionView *selection);
void __stdcall SetMenuSelectionCount(MenuSelectionView *selection, int count);
int __stdcall GetMenuSelectionCurrent(const MenuSelectionView *selection);
void __stdcall ResetMenuSelectionDefaults(MenuSelectionView *selection);
