#include "SessionReplayOwnerLifetime.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <string.h>

namespace
{
struct ReplayOwnerChainElement : ChainElement
{
    ReplayOwnerChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0; link.element = this; link.next = 0; link.previous = 0;
    }
};
__forceinline ChainElement *MakeReplayOwnerChain(ChainCallback callback, void *context)
{
    ChainElement *element = new ReplayOwnerChainElement;
    element->SetCallback(callback);
    element->context = context;
    element->flags = (element->flags & ~2u) | 1u;
    return element;
}
__forceinline void RemoveReplayOwnerChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (!element) return;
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
}
SessionReplayOwnerView::SessionReplayOwnerView()
{
    memset(this, 0, sizeof(*this));
    stateFlags |= 2;
    g_SessionOwner4510 = this;
}
int __stdcall InitializeSessionReplayOwner(SessionReplayOwnerView *self)
{
    ChainElement *element = MakeReplayOwnerChain(SessionReplayOwnerUpdateCallback, self);
    AddToUpdateChain(element, 9);
    self->updateChain = element;
    element = MakeReplayOwnerChain(SessionReplayOwnerDrawCallback, self);
    AddToDrawChain(element, 61);
    self->drawChain = element;
    self->firstTime.SetFrame(-1);
    self->secondTime.SetFrame(-1);
    return 0;
}
void DestroySessionOwner4510(void *view)
{
    SessionReplayOwnerView *self = static_cast<SessionReplayOwnerView *>(view);
    RemoveReplayOwnerChain(self->updateChain);
    RemoveReplayOwnerChain(self->drawChain);
    for (int i = 0; i < 25; ++i)
    {
        ReplaySessionView *replay = self->replays[i];
        if (replay) delete replay;
    }
    g_SessionOwner4510 = 0;
}
SessionReplayOwnerView *__cdecl CreateSessionReplayOwner()
{
    SessionReplayOwnerView *self = new SessionReplayOwnerView;
    if (InitializeSessionReplayOwner(self))
    {
        if (self) { DestroySessionOwner4510(self); operator delete(self); }
        return 0;
    }
    return self;
}
