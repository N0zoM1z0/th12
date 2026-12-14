#include "RuntimeChainRegistration.hpp"
#include "ChainRegistration.hpp"

extern "C" ChainElement *__stdcall RuntimeChainRegistrationProbe(int operation,
    ChainCallback callback, int priority, void *context, ChainElement *element)
{
    switch (operation)
    {
    case 0: return RegisterEnabledRuntimeUpdate(callback, priority, context);
    case 1: return RegisterEnabledRuntimeDraw(callback, priority, context);
    case 2: return RegisterDisabledRuntimeUpdate(callback, priority, context);
    case 3: return RegisterDisabledRuntimeDraw(callback, priority, context);
    case 4: AddToUpdateChain(element, priority); break;
    default: AddToDrawChain(element, priority); break;
    }
    return element;
}
