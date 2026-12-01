#include "SessionActorFilesLifetime.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include "ErrorLog.hpp"
#include <new>
#include <string.h>

namespace
{
struct ActorFilesChainElement : ChainElement
{
    ActorFilesChainElement()
    {
        flags &= ~1u;
        callback=0; unknown0c=0; auxiliaryCallback=0;
        priority=0; link.element=this; link.next=0; link.previous=0;
    }
};
__forceinline ChainElement *MakeActorFilesChain(ChainCallback callback, void *context)
{
    ChainElement *element=new ActorFilesChainElement;
    element->SetCallback(callback); element->context=context;
    element->flags=(element->flags & ~2u) | 1u;
    return element;
}
__forceinline void RemoveActorFilesChain(ChainElement *element)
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
SessionActorFileRecordView::SessionActorFileRecordView() {}
SessionActorFileRecordView::~SessionActorFileRecordView() {}
SessionActorFilesStorageView::SessionActorFilesStorageView()
{
    memset(this,0,sizeof(*this));
    g_SecondaryActorFiles=reinterpret_cast<SecondaryHostFilesView *>(this);
}
int __stdcall InitializeSessionActorFiles(SessionActorFilesStorageView *self)
{
    self->file=reinterpret_cast<AnimationFileView *>(
        AcquireAnimationDocument(6,g_SessionActorAnimationFilename));
    if (!self->file)
    {
        AppendLog(&g_RuntimeLog.buffer,g_SessionActorAnimationError);
        return -1;
    }
    self->nextRecord=self->records;
    self->records[2000].state532=5;
    ChainElement *element=MakeActorFilesChain(SessionActorFilesUpdateCallback,self);
    AddToUpdateChain(element,21); self->updateChain=element;
    element=MakeActorFilesChain(SessionActorFilesDrawCallback,self);
    AddToDrawChain(element,31); self->drawChain=element;
    return 0;
}
void __cdecl ResetSessionActorFiles()
{
    SessionActorFilesStorageView *self=reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    MarkMenuFileAnimations(g_RenderBatch,self->file);
    memset(self->records,0,sizeof(self->records));
    self->nextRecord=self->records;
    self->records[2000].state532=5;
}
SessionActorFilesStorageView::~SessionActorFilesStorageView()
{
    RemoveActorFilesChain(updateChain);
    RemoveActorFilesChain(drawChain);
    MarkMenuFileAnimations(g_RenderBatch,file);
    g_SecondaryActorFiles=0;
}
SessionActorFilesStorageView *__cdecl CreateSessionActorFiles()
{
    SessionActorFilesStorageView *self=new SessionActorFilesStorageView;
    if (InitializeSessionActorFiles(self)) { delete self; return 0; }
    return self;
}
void __cdecl ReleaseSessionActorFiles()
{
    SessionActorFilesStorageView *self=reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    if (self) delete self;
}
