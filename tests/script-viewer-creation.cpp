#include "ScriptViewerCreation.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
ScriptViewerStartupView *g_ScriptViewer;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryMasterView *g_SecondaryMaster;
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
void *g_SessionOwner43e4,*g_SessionOwner43c4,*g_SessionOwner4524;
unsigned int g_StageVariant,g_NextStageVariant;
const char *g_SessionHostAssetTables[8][16];
const char **g_SessionHostAssetTable;
float g_AnimationTimeScale=1.0f;

namespace
{
ChainManagerView manager;
ScriptViewerLifetimeView *allocation;
unsigned char *storage;
void *chains[2];
int attempts,failAt,ownerDeletes,chainDeletes,vmClears,ownerClears;
bool tracking;
const unsigned int pattern=0xa5a5a5a5u;

void Redzones()
{
    for(int i=0;i<16;++i)assert(storage[i]==0xa5 && storage[16+0x790+i]==0xa5);
}
void Defaults(const ScriptViewerSelectionStorage &selection)
{
    assert(selection.wrapEnabled==1 && selection.depth==0 && selection.position.current==0);
    assert(selection.position.count==999 && selection.excludedCount==0);
    assert(static_cast<unsigned int>(selection.position.previous)==pattern);
    assert(static_cast<unsigned int>(selection.savedCurrent[0])==pattern);
    assert(static_cast<unsigned int>(selection.savedCount[15])==pattern);
    assert(static_cast<unsigned int>(selection.excluded[0])==pattern);
}
void ClearedOwner()
{
    assert(vmClears==1 && ownerClears==1 && allocation->stateFlags==2);
    assert(g_ScriptViewer==reinterpret_cast<ScriptViewerStartupView *>(allocation));
    const unsigned char *p=reinterpret_cast<unsigned char *>(allocation);
    for(unsigned int i=4;i<sizeof(*allocation);++i)assert(p[i]==0);
    assert(!allocation->vm.spriteId && !allocation->worker.entry);
    Redzones();
}
void Chain(ChainElement *element,int which)
{
    assert(element==chains[which] && element->context==allocation);
    assert(element->flags==0xa6a6a6a7u && element->priority==(which ? 46 : 5));
    assert(!element->unknown0c && !element->auxiliaryCallback);
    assert(element->link.element==element && !element->link.next);
    assert(element->link.previous==(which ? &manager.drawHead.link : &manager.updateHead.link));
    assert(element->callback==(which ? ScriptViewerDrawCallback : ScriptViewerUpdateCallback));
}
void Example(int failure,bool constructOnly)
{
    memset(&manager,0,sizeof(manager));g_ChainManager=&manager;
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    allocation=0;storage=0;chains[0]=chains[1]=0;
    attempts=ownerDeletes=chainDeletes=vmClears=ownerClears=0;failAt=failure;
    g_ScriptViewer=reinterpret_cast<ScriptViewerStartupView *>(0x1234);
    g_SessionHostAssetTable=g_SessionHostAssetTables[3];
    g_StageVariant=0x12345678;g_NextStageVariant=0x87654321;
    tracking=true;bool caught=false;
    try
    {
        ScriptViewerLifetimeView *result=constructOnly ? new ScriptViewerLifetimeView : CreateScriptViewer();
        assert(!failure && result==allocation);
        if(constructOnly)
        {
            assert(attempts==1);ClearedOwner();
            assert(g_StageVariant==0x12345678 && g_NextStageVariant==0x87654321);
            assert(g_SessionHostAssetTable==g_SessionHostAssetTables[3]);
        }
        else
        {
            assert(attempts==3);Chain(result->updateChain,0);Chain(result->drawChain,1);
            assert(g_SessionHostAssetTable==g_SessionHostAssetTables[0]);
            assert(g_StageVariant==77 && !g_NextStageVariant);
            assert(result->updateChain->callback(result)==73);
            assert(result->drawChain->callback(result)==1);
        }
    }
    catch(const std::bad_alloc &)
    {
        caught=true;assert(failure && attempts==failure && !ownerDeletes && !chainDeletes);
        if(failure==1)
        {
            assert(!allocation && !vmClears && !ownerClears);
            assert(g_ScriptViewer==reinterpret_cast<ScriptViewerStartupView *>(0x1234));
            assert(g_StageVariant==0x12345678 && g_NextStageVariant==0x87654321);
        }
        else
        {
            assert(g_ScriptViewer==reinterpret_cast<ScriptViewerStartupView *>(allocation));
            assert(!allocation->drawChain && g_SessionHostAssetTable==g_SessionHostAssetTables[0]);
            if(failure==2)assert(!allocation->updateChain && !g_StageVariant && !g_NextStageVariant);
            else {Chain(allocation->updateChain,0);assert(g_StageVariant==77 && !g_NextStageVariant);}
        }
    }
    assert(caught==(failure!=0));
    if(allocation)
    {
        // Registration exceptions leave the published partial object to the
        // caller. Its real parent destructor removes any already linked chain.
        delete allocation;
        assert(!g_ScriptViewer && ownerDeletes==1);
        assert(chainDeletes==(constructOnly || failure==2 ? 0 : failure==3 ? 1 : 2));
        assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
        Redzones();free(storage);
    }
    tracking=false;
}
}

void *__cdecl operator new(size_t bytes)
{
    if(!tracking) {void *p=malloc(bytes);if(!p)throw std::bad_alloc();return p;}
    if(++attempts==failAt)throw std::bad_alloc();
    if(attempts==1)
    {
        assert(bytes==0x790);storage=static_cast<unsigned char *>(malloc(bytes+32));assert(storage);
        memset(storage,0xa5,bytes+32);allocation=reinterpret_cast<ScriptViewerLifetimeView *>(storage+16);
        return allocation;
    }
    assert(bytes==0x24 && attempts<=3);
    if(attempts==2)
    {
        ClearedOwner();assert(!g_StageVariant && !g_NextStageVariant);
        assert(g_SessionHostAssetTable==g_SessionHostAssetTables[0]);
        g_StageVariant=77;
    }
    else {Chain(allocation->updateChain,0);assert(!allocation->drawChain);}
    void *p=malloc(bytes);assert(p);memset(p,0xa6,bytes);chains[attempts-2]=p;return p;
}
void __cdecl operator delete(void *pointer)
{
    if(tracking && pointer && pointer==allocation)
    {
        assert(!g_ScriptViewer && !allocation->vm.generatedVertices && !allocation->worker.thread);
        assert(!ownerDeletes++);Redzones();return;
    }
    if(tracking && pointer && (pointer==chains[0] || pointer==chains[1]))
    {
        ChainElement *p=static_cast<ChainElement *>(pointer);
        assert(!p->callback && !p->link.previous && !p->link.next);++chainDeletes;
    }
    free(pointer);
}
extern "C" void *__cdecl FixtureMemset(void *destination,int value,size_t bytes)
{
    assert(tracking && allocation && value==0);
    assert(g_ScriptViewer==reinterpret_cast<ScriptViewerStartupView *>(0x1234));
    Defaults(allocation->folders);Defaults(allocation->files);Defaults(allocation->entries);
    assert(!allocation->worker.thread && !allocation->worker.threadId &&
        !allocation->worker.stopRequested && !allocation->worker.active);
    assert(*reinterpret_cast<void **>(&allocation->worker)!=0);
    assert(allocation->worker.unknown014==pattern &&
        allocation->worker.entry==reinterpret_cast<void *>(pattern));
    assert(allocation->stateFlags==pattern && allocation->unknown02c==pattern);
    if(bytes==sizeof(SceneAnimationVmView))
    {assert(destination==&allocation->vm && !vmClears++ && !ownerClears);}
    else
    {assert(bytes==0x790 && destination==allocation && vmClears==1 && !ownerClears++);assert(allocation->vm.spriteId==-1);}
    Redzones();return memset(destination,value,bytes);
}
int __fastcall ScriptViewerUpdateCallback(void *context) {assert(context==allocation);return 73;}
int __fastcall ScriptViewerDrawCallback(void *context) {assert(context==allocation);return 1;}

// Explicit unused child boundaries. Native comparisons always link their real
// providers; these cases construct only a viewer with null child globals.
SessionHostStorageView::~SessionHostStorageView() {assert(false);}
SessionReferencesLifetimePrefixView::~SessionReferencesLifetimePrefixView() {assert(false);}
SessionActorFilesStorageView::~SessionActorFilesStorageView() {assert(false);}
SessionActorFileRecordView::~SessionActorFileRecordView() {}
void __stdcall DestroySecondaryMaster(SecondaryMasterView *) {assert(false);}
SessionVmOwner43c4View::~SessionVmOwner43c4View() {assert(false);}
SessionRetainedPoolStorageView::~SessionRetainedPoolStorageView() {assert(false);}
SessionVmOwner4524PrefixView::~SessionVmOwner4524PrefixView() {assert(false);}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Example(0,true);Example(0,false);Example(1,false);Example(2,false);Example(3,false);
    puts("Script viewer construction/registration/factory/exception examples passed");
    return 0;
}
