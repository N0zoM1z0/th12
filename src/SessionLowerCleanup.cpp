#include <stdlib.h>
// The CRT deallocator does not throw C++ exceptions. Make that contract
// visible before the inline VM member destructor is parsed under /EHs.
extern "C" __declspec(nothrow) void __cdecl free(void *);
#include "SessionLowerCleanup.hpp"
#include "MainRuntime.hpp"
#include <new>

extern int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
namespace
{
__forceinline void RemoveLowerChain(ChainElement *element)
{
    ChainManagerView *manager=g_ChainManager;
    if(!element)return;
    if(g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    UnregisterChainElement(manager,element);
    if(g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
}
void DestroySessionOwner44f4(void *view)
{
    SessionListOwner44f4PrefixView *self=static_cast<SessionListOwner44f4PrefixView *>(view);
    RemoveLowerChain(self->updateChain);RemoveLowerChain(self->drawChain);
    for(SessionOwnedNodeView *node=self->first;node;)
    {
        void (__thiscall *release)(SessionOwnedNodeView *)=node->vtable->release;
        SessionOwnedNodeView *next=node->next;
        release(node);
        node->previous->next=node->next;
        if(node->next)node->next->previous=node->previous;
        operator delete(node);
        node=next;
    }
    g_SessionOwner44f4=0;
}
SessionVmOwner4524PrefixView::~SessionVmOwner4524PrefixView()
{
    RemoveLowerChain(updateChain);RemoveLowerChain(drawChain);
    g_SessionOwner4524=0;
}
void DestroySessionOwner4534(void *view)
{
    SessionThreeChainOwner4534PrefixView *self=static_cast<SessionThreeChainOwner4534PrefixView *>(view);
    RemoveLowerChain(self->updateChain);RemoveLowerChain(self->drawChain);RemoveLowerChain(self->auxiliaryChain);
    AnimationVmId id(self->animationId);
    g_SessionOwner4534=0;
    ReleaseSecondaryAnimation(id);
    self->animationId=0;
}
void DestroySessionOwner43d4(void *view)
{
    SessionFileOwner43d4PrefixView *self=static_cast<SessionFileOwner43d4PrefixView *>(view);
    RenderBatchView *renderer=g_RenderBatch;
    AnimationFileView *file=self->file;
    MarkMenuFileAnimations(renderer,file);
    RemoveLowerChain(self->updateChain);RemoveLowerChain(self->drawChain);
    g_SessionOwner43d4=0;
}
SessionVmOwner43c4View::~SessionVmOwner43c4View()
{
    if(selectionGate && g_SessionHostSecondarySelection+2*g_SessionHostPrimarySelection==5)
    {
        ReleaseSecondaryAnimation(AnimationVmId(animationIds[0]));animationIds[0]=0;
        AdjustSessionSettingValue(&g_SessionSettings,10);
    }
    ReleaseSecondaryAnimation(AnimationVmId(animationIds[0]));animationIds[0]=0;
    ReleaseSecondaryAnimation(AnimationVmId(animationIds[1]));animationIds[1]=0;
    ReleaseSecondaryAnimation(AnimationVmId(animationIds[2]));animationIds[2]=0;
    RemoveLowerChain(updateChain);RemoveLowerChain(drawChain);RemoveLowerChain(auxiliaryChain);
    VmBindingBlockView *block=bindings;
    g_SessionOwner43c4=0;
    if(block)delete block;
    bindings=0;
    if(data){free(data);data=0;}
}
