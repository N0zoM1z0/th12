#include "RuntimeChainLifetime.hpp"
#include "RuntimeWorker.hpp"
extern "C" int __stdcall RuntimeChainLifetimeProbe(int operation, ChainManagerView *manager,
    ChainElement *head, RuntimeWorkerView *worker)
{
    if (operation == 0) DestroyRuntimeChainManager(manager);
    else if (operation == 1) ClearRuntimeChainList(head, manager);
    else if (operation == 2) UnregisterChainElement(manager, head);
    else if (operation == 3) return manager->ExecuteUpdateChain();
    else worker->Stop();
    return 0;
}
