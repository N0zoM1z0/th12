#include "SessionReferencesLifetime.hpp"
#include "AnimationDocument.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
__forceinline void RemoveReferencesChain(ChainElement *element)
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
SessionReferencesLifetimePrefixView::~SessionReferencesLifetimePrefixView()
{
    RemoveReferencesChain(updateChain); RemoveReferencesChain(drawChain);
    RenderBatchView *renderer = g_RenderBatch;
    g_SecondaryActorReferences = 0;
    if (g_StageResourceFlags & 1)
    {
        MarkMenuFileAnimations(renderer, file);
        g_SessionRetainedReferencesData = data;
    }
    else
    {
        AnimationDocumentView *&slot = reinterpret_cast<AnimationDocumentSlotsView *>(renderer)->files[7];
        AnimationDocumentView *document = slot;
        if (document) { DestroyAnimationDocument(document); operator delete(slot); slot = 0; }
        if (data) { free(data); data = 0; }
        g_SessionRetainedReferencesData = 0;
    }
}
void __cdecl ReleaseSessionReferences()
{
    SecondaryActorReferencesView *self = g_SecondaryActorReferences;
    if (self)
    {
        reinterpret_cast<SessionReferencesLifetimePrefixView *>(self)->~SessionReferencesLifetimePrefixView();
        operator delete(self);
    }
}
