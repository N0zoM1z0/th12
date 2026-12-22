#pragma once
struct SecondaryDebugSelectionView
{
    int current, previous, count;
};
int __stdcall SelectMenuItem(SecondaryDebugSelectionView *selection, int value);
