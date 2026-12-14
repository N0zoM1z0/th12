#include "RuntimeChainOperations.hpp"
#include "RuntimeChainLifetime.hpp"
#include "RuntimeWorker.hpp"

extern "C" ChainElement *__stdcall RuntimeChainOperationsProbe(int operation,
    ChainManagerView *manager, ChainElement *element, ChainCallback callback,
    ChainElement *head, RuntimeWorkerView *worker)
{
    switch (operation)
    {
    case 0: return AllocateRuntimeChainElement(callback);
    case 1: RemoveRuntimeChainElementLocked(manager, element); break;
    case 2: StopAndClearRuntimeChains(manager); break;
    case 3: ClearRuntimeChainList(head, manager); break;
    case 4: UnregisterChainElement(manager, element); break;
    case 5: manager->ExecuteUpdateChain(); break;
    default: worker->Stop(); break;
    }
    return element;
}
