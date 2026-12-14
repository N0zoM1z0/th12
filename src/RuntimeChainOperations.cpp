#include "RuntimeChainOperations.hpp"
#include "RuntimeChainLifetime.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
struct RuntimeChainElementStorage : ChainElement
{
    RuntimeChainElementStorage()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};
}

ChainElement *__stdcall AllocateRuntimeChainElement(ChainCallback callback)
{
    ChainElement *element = new RuntimeChainElementStorage;
    element->flags |= 1;
    element->SetCallback(callback);
    return element;
}

void __stdcall RemoveRuntimeChainElementLocked(ChainManagerView *manager, ChainElement *element)
{
    if (!manager) return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    UnregisterChainElement(manager, element);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}

void __stdcall StopAndClearRuntimeChains(ChainManagerView *manager)
{
    reinterpret_cast<RuntimeSessionWorkerFieldsView *>(&g_MainRuntime)->worker.Stop();
    manager->updatesPaused = 1;
    manager->ExecuteUpdateChain();
    ClearRuntimeChainList(&manager->updateHead, manager);
    ClearRuntimeChainList(&manager->drawHead, manager);
}
