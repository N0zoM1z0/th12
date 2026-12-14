#include "RuntimeChainOperations.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>
#include <new>

MainRuntimeView g_MainRuntime = {0};
ChainManagerView *g_ChainManager;

namespace
{
int calls, auxiliaryCalls;
ChainManagerView manager, unrelated;
ChainElement elements[4];

RuntimeWorkerView &Worker()
{
    return reinterpret_cast<RuntimeSessionWorkerFieldsView *>(&g_MainRuntime)->worker;
}
int __fastcall Callback(void *context)
{
    assert(context == &manager);
    ++calls;
    return 1;
}
int __fastcall Auxiliary(void *context)
{
    assert(context == &manager);
    assert(manager.updatesPaused == 1);
    assert(!Worker().thread && Worker().stopRequested == 1 && !Worker().active && !Worker().entry);
    assert(g_MainRuntime.criticalDepth[0] == ((g_MainRuntime.flags & 0x8000) ? 1 : 0));
    ++auxiliaryCalls;
    return 1;
}
void Reset(bool locking)
{
    memset(&manager, 0, sizeof(manager));
    memset(&unrelated, 0x5a, sizeof(unrelated));
    memset(elements, 0, sizeof(elements));
    manager.updateHead.link.element = &manager.updateHead;
    manager.drawHead.link.element = &manager.drawHead;
    g_ChainManager = &unrelated;
    g_MainRuntime.flags = locking ? 0x8000 : 0;
    assert(!g_MainRuntime.criticalDepth[0]);
    calls = auxiliaryCalls = 0;
}
void Append(ChainElement &head, ChainElement &element)
{
    ChainNode *node = &head.link;
    while (node->next) node = node->next;
    element.link.element = &element;
    node->next = &element.link;
    element.link.previous = node;
    element.link.next = 0;
}
void Allocation(bool locking)
{
    Reset(locking);
    ChainElement *element = AllocateRuntimeChainElement(Callback);
    assert(element && element->callback == Callback && (element->flags & 1));
    assert(!element->priority && !element->unknown0c && !element->auxiliaryCallback);
    assert(element->link.element == element && !element->link.next && !element->link.previous);
    element->context = &manager;
    assert(element->callback(element->context) == 1 && calls == 1);
    Append(manager.updateHead, *element);
    RemoveRuntimeChainElementLocked(&manager, element); // actual CRT delete
    assert(!manager.updateHead.link.next && !g_MainRuntime.criticalDepth[0]);
    element = AllocateRuntimeChainElement(0);
    assert(element && !element->callback && (element->flags & 1));
    Append(manager.drawHead, *element);
    RemoveRuntimeChainElementLocked(&manager, element);
    assert(!manager.drawHead.link.next && !g_MainRuntime.criticalDepth[0]);
}
void Removal(bool locking)
{
    Reset(locking);
    ChainManagerView saved = unrelated;
    for (int i = 0; i < 3; ++i)
    {
        elements[i].flags = 2;
        elements[i].callback = Callback;
        elements[i].context = &manager;
        Append(manager.updateHead, elements[i]);
    }
    ChainElement before = elements[1];
    RemoveRuntimeChainElementLocked(0, &elements[1]);
    assert(!memcmp(&before, &elements[1], sizeof(before)));
    RemoveRuntimeChainElementLocked(&manager, &elements[1]);
    assert(elements[0].link.next == &elements[2].link);
    assert(elements[2].link.previous == &elements[0].link);
    assert(!elements[1].callback && !elements[1].link.next && !elements[1].link.previous);
    assert(elements[1].flags == 2 && elements[1].context == &manager);
    RemoveRuntimeChainElementLocked(&manager, 0);
    RemoveRuntimeChainElementLocked(&manager, &elements[3]);
    assert(!g_MainRuntime.criticalDepth[0] && !memcmp(&saved, &unrelated, sizeof(saved)));
    assert(!calls);
}
void Stop(bool locking)
{
    Reset(locking);
    RuntimeWorkerView &worker = Worker();
    worker.thread = CreateEventA(0, TRUE, TRUE, 0);
    assert(worker.thread);
    worker.active = 1;
    worker.stopRequested = 0;
    worker.entry = &manager;
    worker.threadId = 91;
    worker.unknown014 = 0x12345678;
    ChainManagerView saved = unrelated;
    for (int i = 0; i < 4; ++i)
    {
        elements[i].flags = 2;
        elements[i].callback = Callback;
        elements[i].auxiliaryCallback = Auxiliary;
        elements[i].context = &manager;
        Append(i < 2 ? manager.updateHead : manager.drawHead, elements[i]);
    }
    manager.updateHead.callback = Callback;
    manager.drawHead.callback = Callback;
    StopAndClearRuntimeChains(&manager);
    assert(manager.updatesPaused == 1 && !manager.updateHead.link.next && !manager.drawHead.link.next);
    assert(manager.updateHead.callback == Callback && manager.drawHead.callback == Callback);
    assert(calls == 0 && auxiliaryCalls == 2 && !g_MainRuntime.criticalDepth[0]);
    assert(!worker.thread && worker.stopRequested == 1 && !worker.active && !worker.entry);
    assert(worker.threadId == 91 && worker.unknown014 == 0x12345678);
    assert(!memcmp(&saved, &unrelated, sizeof(saved)));
    for (int i = 0; i < 4; ++i)
        assert(!elements[i].callback && !elements[i].link.next && !elements[i].link.previous);
    StopAndClearRuntimeChains(&manager);
    assert(auxiliaryCalls == 2 && !g_MainRuntime.criticalDepth[0]);
}
}

int main()
{
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);
    for (int locking = 0; locking < 2; ++locking)
    {
        Allocation(locking != 0);
        Removal(locking != 0);
        Stop(locking != 0);
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);
    return 0;
}
