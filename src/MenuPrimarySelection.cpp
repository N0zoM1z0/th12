#include "MenuPrimary.hpp"

int __fastcall SelectMenuItem(int value, SecondaryDebugSelectionView *selection)
{
    const int count = selection->count;
    if (count)
    {
        if (value >= count)
            return selection->current = count - 1;
        const int nonnegativeMask = value < 0 ? 0 : -1;
        return selection->current = value & nonnegativeMask;
    }
    return selection->current = value;
}
