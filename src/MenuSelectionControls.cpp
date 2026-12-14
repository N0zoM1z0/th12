#include "MenuSelectionControls.hpp"

void __stdcall EnableMenuSelectionWrap(MenuSelectionView *selection)
{
    selection->wrapEnabled = 1;
}

int __stdcall MoveMenuSelectionPrevious(MenuSelectionView *selection)
{
    return MoveMenuSelection(selection, -1);
}

int __stdcall MoveMenuSelectionNext(MenuSelectionView *selection)
{
    return MoveMenuSelection(selection, 1);
}

void MenuSelectionView::SetCount(int count)
{
    position.count = count;
}

void __stdcall SetMenuSelectionCount(MenuSelectionView *selection, int count)
{
    selection->SetCount(count);
}

int __stdcall GetMenuSelectionCurrent(const MenuSelectionView *selection)
{
    return selection->position.current;
}

void __stdcall ResetMenuSelectionDefaults(MenuSelectionView *selection)
{
    selection->depth = 0;
    selection->position.current = 0;
    selection->excludedCount = 0;
    selection->wrapEnabled = 1;
    selection->position.count = 999;
}
