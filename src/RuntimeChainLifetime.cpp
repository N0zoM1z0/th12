#include "RuntimeChainLifetime.hpp"
#include "MainRuntime.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"

void __stdcall ClearRuntimeChainList(ChainElement *head, ChainManagerView *manager)
{
    for (ChainNode *node = head->link.next; node;)
    {
        ChainElement *element = node->element;
        ChainNode *next = node->next;
        if (element)
        {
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
        node = next;
    }
}

void __stdcall DestroyRuntimeChainManager(ChainManagerView *manager)
{
    reinterpret_cast<RuntimeSessionWorkerFieldsView *>(&g_MainRuntime)->worker.Stop();
    manager->updatesPaused = 1;
    manager->ExecuteUpdateChain();
    ClearRuntimeChainList(&manager->updateHead, manager);
    ClearRuntimeChainList(&manager->drawHead, manager);
    manager->drawHead.callback = 0;
    manager->drawHead.unknown0c = 0;
    manager->drawHead.auxiliaryCallback = 0;
    manager->updateHead.callback = 0;
    manager->updateHead.unknown0c = 0;
    manager->updateHead.auxiliaryCallback = 0;
}
