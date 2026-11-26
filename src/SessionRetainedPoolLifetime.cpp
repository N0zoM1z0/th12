#include "SessionRetainedPoolLifetime.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
struct RetainedPoolChainElement : ChainElement
{
    RetainedPoolChainElement()
    {
        flags&=~1u;
        callback=0; unknown0c=0; auxiliaryCallback=0;
        priority=0; link.element=this; link.next=0; link.previous=0;
    }
};
__forceinline ChainElement *MakeRetainedPoolChain(ChainCallback callback,void *context)
{
    ChainElement *element=new RetainedPoolChainElement;
    element->SetCallback(callback); element->context=context;
    element->flags=(element->flags & ~2u) | 1u;
    return element;
}
__forceinline void RemoveRetainedPoolChain(ChainElement *element)
{
    ChainManagerView *manager=g_ChainManager;
    if (!element) return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    UnregisterChainElement(manager,element);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
}
int __stdcall InitializeSessionRetainedPool(SessionRetainedPoolStorageView *self)
{
    ChainElement *element=MakeRetainedPoolChain(SessionRetainedPoolUpdateCallback,self);
    AddToUpdateChain(element,22); self->updateChain=element;
    element=MakeRetainedPoolChain(SessionRetainedPoolDrawCallback,self);
    AddToDrawChain(element,27); self->drawChain=element;
    return 0;
}
SessionRetainedPoolStorageView::~SessionRetainedPoolStorageView()
{
    RemoveRetainedPoolChain(updateChain);
    RemoveRetainedPoolChain(drawChain);
    g_SessionRetainedPool=0;
}
SessionRetainedPoolStorageView *__cdecl CreateSessionRetainedPool()
{
    SessionRetainedPoolStorageView *self=new SessionRetainedPoolStorageView;
    if (InitializeSessionRetainedPool(self)) { delete self; return 0; }
    return self;
}
void __cdecl ReleaseSessionRetainedPool()
{
    SessionRetainedPoolStorageView *self=reinterpret_cast<SessionRetainedPoolStorageView *>(g_SessionRetainedPool);
    if (self) delete self;
}
