#include "RuntimeChainRegistration.hpp"
#include "RuntimeChainOperations.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime = {0};
ChainManagerView *g_ChainManager;

namespace
{
ChainManagerView manager;
int calls;
int trace[8];

int __fastcall Callback(void *context)
{
    assert(!g_MainRuntime.criticalDepth[0]);
    assert(calls < 8);
    trace[calls++] = *static_cast<int *>(context);
    return 1;
}

void CheckElement(ChainElement *element, int priority, int *context, bool enabled)
{
    assert(element && element->priority == priority);
    assert(element->context == context && element->callback == Callback);
    assert((element->flags & 3) == (enabled ? 3u : 1u));
    assert(!element->unknown0c && !element->auxiliaryCallback);
    assert(element->link.element == element);
}

void CheckList(ChainElement &head, ChainElement *first, ChainElement *second, ChainElement *third)
{
    assert(head.link.next == &first->link && first->link.previous == &head.link);
    assert(first->link.next == &second->link && second->link.previous == &first->link);
    assert(second->link.next == &third->link && third->link.previous == &second->link);
    assert(!third->link.next);
}

void Example(bool locking)
{
    memset(&manager, 0, sizeof(manager));
    manager.updateHead.link.element = &manager.updateHead;
    manager.drawHead.link.element = &manager.drawHead;
    g_ChainManager = &manager;
    g_MainRuntime.flags = locking ? 0x8000 : 0;
    assert(!g_MainRuntime.criticalDepth[0]);
    calls = 0;
    int input[] = {11, 12, 13, 21, 22, 23};

    ChainElement *u1 = RegisterEnabledRuntimeUpdate(Callback, 10, &input[0]);
    ChainElement *u2 = RegisterDisabledRuntimeUpdate(Callback, -2, &input[1]);
    ChainElement *u3 = RegisterEnabledRuntimeUpdate(Callback, 10, &input[2]);
    ChainElement *d1 = RegisterEnabledRuntimeDraw(Callback, 10, &input[3]);
    ChainElement *d2 = RegisterDisabledRuntimeDraw(Callback, -2, &input[4]);
    ChainElement *d3 = RegisterEnabledRuntimeDraw(Callback, 10, &input[5]);
    CheckElement(u1, 10, &input[0], true);
    CheckElement(u2, -2, &input[1], false);
    CheckElement(u3, 10, &input[2], true);
    CheckElement(d1, 10, &input[3], true);
    CheckElement(d2, -2, &input[4], false);
    CheckElement(d3, 10, &input[5], true);
    CheckList(manager.updateHead, u2, u3, u1);
    CheckList(manager.drawHead, d2, d3, d1);
    assert(!calls && !g_MainRuntime.criticalDepth[0]);

    assert(manager.ExecuteUpdateChain() == 3);
    assert(calls == 2 && trace[0] == 13 && trace[1] == 11);
    assert(ExecuteDrawChain() == 3);
    assert(calls == 4 && trace[2] == 23 && trace[3] == 21);
    assert(!g_MainRuntime.criticalDepth[0]);
    u2->flags |= 2;
    d2->flags |= 2;
    calls = 0;
    assert(manager.ExecuteUpdateChain() == 3);
    assert(ExecuteDrawChain() == 3);
    assert(calls == 6 && trace[0] == 12 && trace[1] == 13 && trace[2] == 11);
    assert(trace[3] == 22 && trace[4] == 23 && trace[5] == 21);

    RemoveRuntimeChainElementLocked(&manager, u3);
    RemoveRuntimeChainElementLocked(&manager, d3);
    assert(u2->link.next == &u1->link && u1->link.previous == &u2->link);
    assert(d2->link.next == &d1->link && d1->link.previous == &d2->link);
    RemoveRuntimeChainElementLocked(&manager, u1);
    RemoveRuntimeChainElementLocked(&manager, u2);
    RemoveRuntimeChainElementLocked(&manager, d1);
    RemoveRuntimeChainElementLocked(&manager, d2);
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
    assert(!g_MainRuntime.criticalDepth[0]);

    ChainElement *noCallback = RegisterDisabledRuntimeUpdate(0, 0, 0);
    assert(noCallback && !noCallback->callback && !noCallback->context);
    assert(manager.ExecuteUpdateChain() == 0);
    RemoveRuntimeChainElementLocked(&manager, noCallback);
    assert(!manager.updateHead.link.next && !g_MainRuntime.criticalDepth[0]);
}
}

int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);
    Example(false);
    Example(true);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);
    return 0;
}
