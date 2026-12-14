#include "Chain.hpp"
#include "MainRuntime.hpp"

namespace
{
__forceinline void EnterChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
}

__forceinline void LeaveChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
}

int ExecuteDrawChain()
{
    ChainManagerView *manager = g_ChainManager;
    EnterChain();
    int count = 0;
    ChainNode *node = manager->drawHead.link.next;
    while (node)
    {
        ChainNode *next = node->next;
        ChainElement *element = node->element;
        if (element->callback)
        {
executeAgain:
            if (element->flags & 2)
            {
                LeaveChain();
                int result = element->callback(element->context);
                EnterChain();
                switch (result)
                {
                case 0:
                    UnregisterChainElement(manager, element);
                    break;
                case 2:
                    goto executeAgain;
                case 4:
                    count = 0;
                    goto loopExit;
                case 3:
                    count = 1;
                    goto loopExit;
                case 5:
                    count = -1;
                    goto loopExit;
                }
            }
            ++count;
        }
        node = next;
    }
loopExit:
    LeaveChain();
    return count;
}

// The actual receiver remains the captured manager across callback/global changes.
int ChainManagerView::ExecuteUpdateChain()
{
    ChainNode *node;
    ChainNode * volatile next;
    ChainElement *element;
    volatile int count;
    int result;

    EnterChain();
restart:
    count = 0;
    node = updateHead.link.next;
    while (node)
    {
        next = node->next;
        element = node->element;
        if (element->callback)
        {
executeAgain:
            if (element->flags & 2)
            {
                if (updatesPaused)
                    goto auxiliary;
                LeaveChain();
                result = element->callback(element->context);
                EnterChain();
                switch (result)
                {
                case 0:
                    UnregisterChainElement(this, element);
                    ++count;
                    node = next;
                    continue;
                case 2:
                    goto executeAgain;
                case 4:
                case 8:
                    count = 0;
                    goto loopExit;
                case 3:
                    count = 1;
                    goto loopExit;
                case 5:
                    count = -1;
                    goto loopExit;
                case 6:
                    goto restart;
                case 7:
auxiliary:
                    if (element->auxiliaryCallback)
                        element->auxiliaryCallback(element->context);
                    break;
                }
            }
            ++count;
        }
        node = next;
    }
loopExit:
    LeaveChain();
    return count;
}
