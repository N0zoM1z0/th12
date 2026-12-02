#include "SessionHostLifetime.hpp"
#include "SessionReferencesLifetime.hpp"
#include "AnimationDocument.hpp"
#include "MainRuntime.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#undef free
extern "C" void __cdecl free(void *);

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
RenderBatchView *g_RenderBatch;
void *g_SessionOwner43e4, *g_SessionRetainedHostData, *g_SessionRetainedReferencesData;
SecondaryActorReferencesView *g_SecondaryActorReferences;
unsigned int g_StageResourceFlags;
float g_AnimationTimeScale;
ErrorLogBufferView g_RuntimeLog;
extern const char g_SessionHostAnimationFilename[]="front.anm";
extern const char g_SessionHostAnimationError[]="fixture acquisition failed";

namespace
{
ChainManagerView manager;
RenderBatchView *firstRenderer, *secondRenderer;
AnimationDocumentView file5, file27;
SceneAnimationVmView marked, unrelated, lateVm, relatedVm;
SceneVmNodeView firstNode, secondNode, lateNode, relatedNode;
SessionHostStorageView *host, *replacementHost;
SessionReferencesLifetimePrefixView *references, *replacementReferences;
SessionRetentionAnimationsPrefixView *child;
void *expectedFree[25], *extraData, *oldData, *lateData, *lateCache;
void *trackedRoot;
int freeCount, expectedCount, tracking, acquireMode, logCount, loadCount;
bool rootFreed, childFreed, injected;
ChainElement *injectedChain;
void SetupNodes()
{
    marked.file=&file27; marked.id=1; marked.flags.value=0;
    unrelated.file=&file5; unrelated.id=2; unrelated.flags.value=0;
    lateVm.file=&file5; lateVm.id=3; lateVm.flags.value=0;
    relatedVm.file=&file5; relatedVm.flags.value=0;
    firstNode.vm=&marked; firstNode.next=&secondNode;
    secondNode.vm=&unrelated; secondNode.next=0;
    lateNode.vm=&lateVm; lateNode.next=0;
    relatedNode.vm=&relatedVm; relatedNode.next=0;
    reinterpret_cast<SceneVmRegistryView *>(firstRenderer)->first=&firstNode;
    reinterpret_cast<SceneVmRegistryView *>(secondRenderer)->first=&lateNode;
    // The binding view's +14 related node uses these same first two link words.
    lateVm.drawNode.next=&relatedNode;
    lateVm.drawNode.previous=0;
}
void Reset()
{
    tracking=freeCount=expectedCount=logCount=loadCount=0;
    rootFreed=childFreed=injected=false; injectedChain=0; trackedRoot=0; child=0;
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(&manager,0,sizeof(manager)); g_ChainManager=&manager;
    memset(firstRenderer,0,0x88ed54); memset(secondRenderer,0,0x88ed54);
    memset(&file5,0,sizeof(file5)); memset(&file27,0,sizeof(file27));
    g_RenderBatch=firstRenderer; g_StageResourceFlags=0; g_AnimationTimeScale=0.5f;
    g_SessionOwner43e4=0; g_SecondaryActorReferences=0;
    g_SessionRetainedHostData=reinterpret_cast<void *>(0x123);
    g_SessionRetainedReferencesData=reinterpret_cast<void *>(0x456);
}
SessionReferencesLifetimePrefixView *NewReferences()
{
    // Use the actual recovered complete constructor and singleton publication.
    SessionReferencesLifetimePrefixView *self=new SessionReferencesLifetimePrefixView;
    assert(g_SecondaryActorReferences==reinterpret_cast<SecondaryActorReferencesView *>(self));
    return self;
}
void Expect(void *pointer) { expectedFree[expectedCount++]=pointer; }
}

void __cdecl operator delete(void *pointer)
{
    if (tracking==5 && pointer && pointer==injectedChain)
    {
        injected=true; host->animationIds[0]=3; g_RenderBatch=secondRenderer;
    }
    if (tracking==2 && pointer && pointer==child)
    {
        assert(host->animations==child && !host->retainedFile);
        for (int i=0;i<8;++i) assert(!child->animationIds[i]);
        childFreed=true;
        g_StageResourceFlags=0;
        host->data=lateData;
        g_SessionOwner43e4=replacementHost;
        g_RenderBatch=secondRenderer;
    }
    if (pointer && pointer==trackedRoot)
    {
        assert(freeCount==expectedCount); rootFreed=true;
        if (tracking==1) assert(g_SessionOwner43e4==replacementHost);
        if (tracking==5) assert(injected && !host->animationIds[0]);
        if (tracking==3) assert(g_SecondaryActorReferences==reinterpret_cast<SecondaryActorReferencesView *>(replacementReferences));
    }
    free(pointer);
}
extern "C" void __cdecl FixtureFree(void *pointer)
{
    if (tracking && pointer)
    {
        assert(freeCount<expectedCount && pointer==expectedFree[freeCount]);
        if (tracking==1 && freeCount==0)
        {
            assert(!g_SessionOwner43e4 && host->finalVm.generatedVertices==pointer);
            g_SessionOwner43e4=replacementHost;
            host->auxiliaryVms[3].generatedVertices=lateData;
            host->finalVm.generatedVertices=extraData;
        }
        if (tracking==3)
        {
            assert(g_SecondaryActorReferences==0 ||
                g_SecondaryActorReferences==reinterpret_cast<SecondaryActorReferencesView *>(replacementReferences));
            if (freeCount==0)
            {
                assert(g_SessionRetainedReferencesData==oldData);
                g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(replacementReferences);
            }
            else g_SessionRetainedReferencesData=lateCache;
        }
        ++freeCount;
    }
    free(pointer);
}
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int index,const char *filename)
{
    assert(index==5 && !strcmp(filename,"front.anm") && g_SessionOwner43e4);
    return acquireMode==0 ? 0 : &file5;
}
int __stdcall LoadSessionHostState(SessionHostStorageView *self)
{ ++loadCount; assert(self==g_SessionOwner43e4 && self->attachedFile==&file5); return acquireMode==1 ? 7 : 0; }
const char *__cdecl AppendLog(LogBufferView *log,const char *format,...)
{ ++logCount; assert(log==&g_RuntimeLog.buffer && format==g_SessionHostAnimationError); return format; }
int __fastcall SessionHostUpdateCallback(void *) { assert(false); return 0; }
int __fastcall SessionHostDrawCallback(void *) { assert(false); return 0; }
int __fastcall SessionHostOverlayCallback(void *) { assert(false); return 0; }
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION) { assert(false); }
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION) { assert(false); }

int main()
{
    firstRenderer=static_cast<RenderBatchView *>(calloc(1,0x88ed54));
    secondRenderer=static_cast<RenderBatchView *>(calloc(1,0x88ed54));
    assert(firstRenderer && secondRenderer);
    Reset(); acquireMode=0;
    assert(!CreateSessionHost() && !g_SessionOwner43e4 && logCount==1 && !loadCount);
    acquireMode=1;
    assert(!CreateSessionHost() && !g_SessionOwner43e4 && logCount==1 && loadCount==1);
    acquireMode=2; host=CreateSessionHost();
    assert(host==g_SessionOwner43e4 && host->stateFlags==2 && !host->finalVm.spriteId);
    assert(host->attachedFile==&file5 && !host->transitionTime.flags && !host->time.flags);
    assert(host->updateChain->priority==25 && host->drawChain->priority==59 && host->overlayChain->priority==44);
    assert(manager.drawHead.link.next==&host->overlayChain->link && host->overlayChain->link.next==&host->drawChain->link);
    // Precleanup clears IDs before chain deletion. A chain's allocator hook
    // publishes a later ID/renderer that the destructor's second pass must read.
    SetupNodes(); lateVm.file=&file27;
    injectedChain=host->updateChain; trackedRoot=host; tracking=5;
    ReleaseSessionHost();
    assert(rootFreed && injected && lateVm.flags.value==0x10000000 && relatedVm.flags.value==0x10000000);
    tracking=0; trackedRoot=0;
    assert(!g_SessionOwner43e4 && !manager.updateHead.link.next && !manager.drawHead.link.next);

    // Actual automatic members: final VM, then arrays4/2/8/8 in reverse order.
    // A late replacement is consumed; an allocation published during its own
    // free is overwritten by that member's unconditional pointer clear.
    Reset(); host=new SessionHostStorageView; replacementHost=new SessionHostStorageView;
    g_SessionOwner43e4=host; trackedRoot=host;
    host->finalVm.generatedVertices=malloc(16); Expect(host->finalVm.generatedVertices);
    oldData=malloc(16); lateData=malloc(16); extraData=malloc(16);
    host->auxiliaryVms[3].generatedVertices=oldData;
    for (int i=3;i>=0;--i)
    {
        if (i!=3) host->auxiliaryVms[i].generatedVertices=malloc(16);
        Expect(i==3 ? lateData : host->auxiliaryVms[i].generatedVertices);
    }
    for (int i=1;i>=0;--i) { host->pairedVms[i].generatedVertices=malloc(16); Expect(host->pairedVms[i].generatedVertices); }
    for (int i=7;i>=0;--i) { host->secondaryVms[i].generatedVertices=malloc(16); Expect(host->secondaryVms[i].generatedVertices); }
    for (int i=7;i>=0;--i) { host->primaryVms[i].generatedVertices=malloc(16); Expect(host->primaryVms[i].generatedVertices); }
    assert(expectedCount==23); tracking=1;
    ReleaseSessionHost();
    assert(rootFreed && freeCount==23 && g_SessionOwner43e4==replacementHost);
    tracking=0; trackedRoot=0; free(oldData); free(extraData); delete replacementHost;

    // File retention is decided before child deletion; data retention is
    // decided again afterwards. The captured host survives global replacement.
    Reset(); SetupNodes(); host=new SessionHostStorageView; replacementHost=new SessionHostStorageView;
    g_SessionOwner43e4=host; host->retainedFile=reinterpret_cast<AnimationFileView *>(&file27);
    reinterpret_cast<AnimationDocumentSlotsView *>(firstRenderer)->files[27]=&file27;
    g_StageResourceFlags=9; oldData=malloc(16); lateData=malloc(16); host->data=oldData;
    child=new SessionRetentionAnimationsPrefixView; memset(child,0,sizeof(*child)); host->animations=child;
    host->animationIds[0]=3; host->transitionId=3;
    host->cleanupState=7; host->flags=4;
    for (int i=0;i<10;++i) host->resetWords[i]=i+1;
    ChainElement inactive; memset(&inactive,0,sizeof(inactive)); inactive.flags=0x42; host->updateChain=&inactive;
    Expect(lateData); tracking=2;
    PrepareSessionHostDestruction(host);
    assert(childFreed && freeCount==1 && !host->data && !host->animations && !host->retainedFile);
    assert(!g_SessionRetainedHostData && g_SessionOwner43e4==replacementHost);
    assert(reinterpret_cast<AnimationDocumentSlotsView *>(firstRenderer)->files[27]==&file27);
    assert(marked.flags.value==0x10000000 && !unrelated.flags.value && lateVm.flags.value==0x10000000);
    assert(relatedVm.flags.value==0x10000000 && inactive.flags==0x40 && host->flags==0x1c4 && !host->cleanupState);
    for (int i=0;i<10;++i) assert(!host->resetWords[i] && !host->animationIds[i]);
    tracking=0; free(oldData); delete host; delete replacementHost;

    // The retained references cache is published before automatic VM cleanup.
    // Its late replacement and a republished singleton survive global release.
    Reset(); references=NewReferences(); replacementReferences=NewReferences();
    references->file=reinterpret_cast<AnimationFileView *>(&file27); SetupNodes();
    references->data=oldData=malloc(16); lateCache=malloc(16);
    references->secondaryVm.generatedVertices=malloc(16); Expect(references->secondaryVm.generatedVertices);
    references->primaryVm.generatedVertices=malloc(16); Expect(references->primaryVm.generatedVertices);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(references);
    g_StageResourceFlags=1; trackedRoot=references; tracking=3;
    ReleaseSessionReferences();
    assert(rootFreed && freeCount==2 && g_SessionRetainedReferencesData==lateCache);
    assert(g_SecondaryActorReferences==reinterpret_cast<SecondaryActorReferencesView *>(replacementReferences));
    assert(marked.flags.value==0x10000000 && !unrelated.flags.value);
    tracking=0; trackedRoot=0; free(oldData); free(lateCache); g_StageResourceFlags=0; delete replacementReferences;

    // Drop path releases slot7 and data, then both VM members.
    Reset(); references=NewReferences(); references->data=malloc(16); Expect(references->data);
    references->secondaryVm.generatedVertices=malloc(16); Expect(references->secondaryVm.generatedVertices);
    references->primaryVm.generatedVertices=malloc(16); Expect(references->primaryVm.generatedVertices);
    AnimationDocumentView *document=new AnimationDocumentView; memset(document,0,sizeof(*document));
    reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[7]=document;
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(references);
    // Tracking mode4 records the frees without injecting replacements.
    trackedRoot=references; tracking=4; ReleaseSessionReferences();
    assert(rootFreed && freeCount==3 && !g_SecondaryActorReferences && !g_SessionRetainedReferencesData);
    assert(!reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[7]);
    tracking=0; free(firstRenderer); free(secondRenderer);
    return 0;
}
