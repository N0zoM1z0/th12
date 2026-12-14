#include "RuntimeChainRegistration.hpp"
#include "RuntimeChainOperations.hpp"
#include "ChainRegistration.hpp"

ChainElement *__stdcall RegisterEnabledRuntimeUpdate(ChainCallback callback, int priority, void *context)
{
    ChainElement *element = AllocateRuntimeChainElement(callback);
    element->flags |= 2;
    element->context = context;
    AddToUpdateChain(element, priority);
    return element;
}

ChainElement *__stdcall RegisterEnabledRuntimeDraw(ChainCallback callback, int priority, void *context)
{
    ChainElement *element = AllocateRuntimeChainElement(callback);
    element->flags |= 2;
    element->context = context;
    AddToDrawChain(element, priority);
    return element;
}

ChainElement *__stdcall RegisterDisabledRuntimeUpdate(ChainCallback callback, int priority, void *context)
{
    ChainElement *element = AllocateRuntimeChainElement(callback);
    element->flags &= ~2u;
    element->context = context;
    AddToUpdateChain(element, priority);
    return element;
}

ChainElement *__stdcall RegisterDisabledRuntimeDraw(ChainCallback callback, int priority, void *context)
{
    ChainElement *element = AllocateRuntimeChainElement(callback);
    element->flags &= ~2u;
    element->context = context;
    AddToDrawChain(element, priority);
    return element;
}
