#include "ChainCallbackClear.hpp"
#include "Chain.hpp"

// The two native unwind calls select the two 24h chain elements.
extern "C" void __stdcall ChainCallbackClearProbe(ChainManagerView *manager, int draw)
{
    if (draw) ClearChainElementCallbacks(&manager->drawHead);
    else ClearChainElementCallbacks(&manager->updateHead);
}
