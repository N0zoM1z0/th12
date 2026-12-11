#include "HintData.hpp"
#include <new>

extern "C" HintDataView *__stdcall HintDataLifetimeProbe(int operation,
    HintOwnerView *owner, HintDataView *storage)
{
    if (operation == 1) return new (storage) HintDataView;
    if (operation == 2) return new HintDataView;
    ClearHintLists(owner);
    return 0;
}
