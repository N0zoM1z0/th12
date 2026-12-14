#include "MenuSelectionControls.hpp"

extern "C" int __stdcall MenuSelectionControlsProbe(
    int operation, int value, MenuSelectionView *selection)
{
    switch (operation)
    {
    case 0: EnableMenuSelectionWrap(selection); break;
    case 1: return MoveMenuSelectionPrevious(selection);
    case 2: return MoveMenuSelectionNext(selection);
    case 3: selection->SetCount(value); break;
    case 4: return GetMenuSelectionCurrent(selection);
    case 5: ResetMenuSelectionDefaults(selection); break;
    default: return MoveMenuSelection(selection, value);
    }
    return 0;
}
