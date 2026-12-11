#include "HintDisplay.hpp"
#include <new>

extern "C" int __stdcall HintDisplayLifetimeProbe(int operation,
    HintDisplayOwnerView *owner)
{
    if (operation == 0) return reinterpret_cast<int>(new (owner) HintDisplayOwnerView);
    if (operation == 1) { PauseHintDisplay(owner); return 0; }
    return reinterpret_cast<int>(&HintDisplayDrawCallback);
}
