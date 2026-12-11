#include "ChainCallbackClear.hpp"
#include "Chain.hpp"

void __stdcall ClearChainElementCallbacks(ChainElement *element)
{
    element->callback = 0;
    element->unknown0c = 0;
    element->auxiliaryCallback = 0;
}
