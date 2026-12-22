#include "MenuPrimary.hpp"

// Separate callers keep the selection provider out of line so LTCG assigns its
// private argument registers. Diagnostic image only.
extern "C" int __stdcall MenuPrimarySelectionProbe(SecondaryDebugSelectionView *first,
    SecondaryDebugSelectionView *second, int value, int other)
{
    return SelectMenuItem(first, value) + SelectMenuItem(second, other) +
        SelectMenuItem(first, other);
}
