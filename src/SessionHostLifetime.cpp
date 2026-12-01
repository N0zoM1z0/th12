#include "SessionHostLifetime.hpp"
#include "AnimationVmBindings.hpp"
#include "VmBindings.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include "ErrorLog.hpp"
#include <new>
#include <string.h>

namespace
{
struct HostChainElement : ChainElement
{
    HostChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0; link.element = this; link.next = 0; link.previous = 0;
    }
};
__forceinline ChainElement *MakeHostChain(ChainCallback callback, void *context)
{
    ChainElement *element = new HostChainElement;
    element->SetCallback(callback); element->context = context;
    element->flags = (element->flags & ~2u) | 1u;
    return element;
}
__forceinline void RemoveHostChain(ChainElement *element)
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
__forceinline void MarkHostVm(AnimationBindingVmView *vm)
{
    if (!vm) return;
    vm->flags |= 0x10000000u;
    if (!vm->marker018)
        for (AnimationBindingNodeView *node = vm->related; node; node = node->next)
            node->vm->flags |= 0x10000000u;
}
__forceinline AnimationBindingVmView *FindHostVm(RenderBatchView *renderer, unsigned int id)
{
    AnimationBindingListsView *lists = reinterpret_cast<AnimationBindingListsView *>(renderer);
    for (AnimationBindingNodeView *node = lists->first; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    for (AnimationBindingNodeView *node = lists->second; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    return 0;
}
__forceinline void MarkAttachedHostFile(SceneVmRegistryView *renderer, AnimationDocumentView *file)
{
    for (SceneVmNodeView *node = renderer->first; node; )
    {
        SceneVmNodeView *next = node->next;
        if (node->vm->file == file) node->vm->flags.value |= 0x10000000u;
        node = next;
    }
    for (SceneVmNodeView *node = renderer->second; node; )
    {
        SceneVmNodeView *next = node->next;
        if (node->vm->file == file) node->vm->flags.value |= 0x10000000u;
        node = next;
    }
}
}
SessionHostStorageView::SessionHostStorageView()
{
    memset(this, 0, sizeof(*this));
    stateFlags |= 2;
    g_SessionOwner43e4 = this;
}
int __stdcall InitializeSessionHost(SessionHostStorageView *self)
{
    self->attachedFile = AcquireAnimationDocument(5, g_SessionHostAnimationFilename);
    if (!self->attachedFile)
    {
        AppendLog(&g_RuntimeLog.buffer, g_SessionHostAnimationError);
        return -1;
    }
    if (LoadSessionHostState(self)) return -1;
    ChainElement *element = MakeHostChain(SessionHostUpdateCallback, self);
    AddToUpdateChain(element, 25); self->updateChain = element;
    element = MakeHostChain(SessionHostDrawCallback, self);
    AddToDrawChain(element, 59); self->drawChain = element;
    element = MakeHostChain(SessionHostOverlayCallback, self);
    AddToDrawChain(element, 44); self->overlayChain = element;
    return 0;
}
void __stdcall PrepareSessionHostDestruction(SessionHostStorageView *self)
{
    RenderBatchView *renderer = g_RenderBatch;
    if (!(g_StageResourceFlags & 9))
    {
        AnimationDocumentView *&slot = reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[27];
        AnimationDocumentView *file = slot;
        if (file) { DestroyAnimationDocument(file); operator delete(slot); slot = 0; }
    }
    else MarkMenuFileAnimations(renderer, self->retainedFile);
    SessionRetentionAnimationsPrefixView *animations = self->animations;
    self->retainedFile = 0;
    if (animations)
    {
        DestroySessionRetentionAnimations(animations);
        operator delete(animations);
        self->animations = 0;
    }
    if (!(g_StageResourceFlags & 9))
    {
        if (self->data) { free(self->data); self->data = 0; }
        self->data = 0;
        g_SessionRetainedHostData = 0;
    }
    else g_SessionRetainedHostData = self->data;
    if (self->updateChain) self->updateChain->flags &= ~2u;
    ReleaseSecondaryAnimation(AnimationVmId(self->transitionIds[0])); self->transitionIds[0] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->transitionIds[1])); self->transitionIds[1] = 0;
    ReleaseSecondaryAnimation(AnimationVmId(self->transitionId)); self->transitionId = 0;
    for (int i = 0; i < 10; ++i) self->resetWords[i] = 0;
    for (int i = 0; i < 10; ++i)
    {
        if (self->animationIds[i]) MarkHostVm(FindHostVm(g_RenderBatch, self->animationIds[i]));
        self->animationIds[i] = 0;
    }
    self->flags |= 0x1c0;
    self->cleanupState = 0;
}
SessionHostStorageView::~SessionHostStorageView()
{
    PrepareSessionHostDestruction(this);
    RemoveHostChain(updateChain); RemoveHostChain(drawChain); RemoveHostChain(overlayChain);
    updateChain = 0;
    ReleaseSecondaryAnimation(AnimationVmId(primaryId)); primaryId = 0;
    ReleaseSecondaryAnimation(AnimationVmId(secondaryId)); secondaryId = 0;
    for (int i = 0; i < 10; ++i)
    {
        if (animationIds[i]) MarkHostVm(FindVmForBinding(animationIds[i]));
        animationIds[i] = 0;
    }
    SceneVmRegistryView *renderer = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    AnimationDocumentView *file = attachedFile;
    MarkAttachedHostFile(renderer, file);
    g_SessionOwner43e4 = 0;
}
SessionHostStorageView *__cdecl CreateSessionHost()
{
    SessionHostStorageView *self = new SessionHostStorageView;
    if (InitializeSessionHost(self)) { delete self; return 0; }
    return self;
}
void __cdecl ReleaseSessionHost()
{
    SessionHostStorageView *self = static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
    if (self) delete self;
}
