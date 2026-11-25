#pragma once
struct SecondaryDebugSelectionView
{
    int current, previous, count;
};
int __fastcall SelectMenuItem(int value, SecondaryDebugSelectionView *selection);
