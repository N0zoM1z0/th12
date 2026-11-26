#include "SessionDistortionGateLifetime.hpp"
#include "AnimationVmBindings.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <string.h>

namespace
{
struct DistortionChainElement : ChainElement
{
    DistortionChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0; link.element = this; link.next = 0; link.previous = 0;
    }
};
__forceinline ChainElement *MakeDistortionChain(ChainCallback callback, void *context)
{
    ChainElement *element = new DistortionChainElement;
    element->SetCallback(callback);
    element->context = context;
    element->flags = (element->flags & ~2u) | 1u;
    return element;
}
__forceinline void RemoveDistortionChain(ChainElement *element)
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
int __stdcall InitializeSessionDistortionGate(StageDistortionGateView *view)
{
    SessionDistortionGateStorageView *self = reinterpret_cast<SessionDistortionGateStorageView *>(view);
    ChainElement *element = MakeDistortionChain(SessionDistortionUpdateCallback, view);
    AddToUpdateChain(element, 23);
    self->updateChain = element;
    element = MakeDistortionChain(SessionDistortionDrawCallback, view);
    AddToDrawChain(element, 10);
    self->drawChain = element;
    self->time.SetFrame(-1);
    return 0;
}
void DestroySessionDistortionGate(StageDistortionGateView *view)
{
    SessionDistortionGateStorageView *self = reinterpret_cast<SessionDistortionGateStorageView *>(view);
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[0]));
    self->animationIds[0] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[1]));
    self->animationIds[1] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->animationIds[2]));
    self->animationIds[2] = 0;
    RemoveDistortionChain(self->updateChain);
    RemoveDistortionChain(self->drawChain);
    g_StageDistortionGate = 0;
}
StageDistortionGateView *__cdecl CreateSessionDistortionGate()
{
    SessionDistortionGateStorageView *self = new SessionDistortionGateStorageView;
    StageDistortionGateView *view = reinterpret_cast<StageDistortionGateView *>(self);
    if (InitializeSessionDistortionGate(view))
    {
        if (self) { DestroySessionDistortionGate(view); operator delete(self); }
        return 0;
    }
    return view;
}
