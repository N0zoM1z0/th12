#include "ScriptViewerLifetime.hpp"
#include "ScriptViewerCreation.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#undef free
extern "C" void __cdecl free(void *);

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
ScriptViewerStartupView *g_ScriptViewer;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryHostFilesView *g_SecondaryActorFiles;
SecondaryMasterView *g_SecondaryMaster;
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
void *g_SessionOwner43e4,*g_SessionOwner43c4,*g_SessionOwner4524;
float g_AnimationTimeScale=1.0f;
unsigned int g_StageVariant,g_NextStageVariant;
const char *g_SessionHostAssetTables[8][16];
const char **g_SessionHostAssetTable;

namespace
{
ScriptViewerLifetimeView *viewer;
ScriptViewerStartupView otherViewer;
ChainManagerView manager,lateManager;
ChainElement *update,*oldDraw,*lateDraw;
void *children[7];
SessionReferencesLifetimePrefixView *oldReferences,*lateReferences;
SessionVmOwner43c4View *old43c4,*late43c4;
bool tracking,childDeleted[7],vmFreed;
int mode,nameCase,nameFrees,childCalls,chainDeletes,enters,leaves,waits,sleeps,closes;
char **tableA,**tableB,**tableC;
char *name0,*name1,*hiddenName;
void *bufferA,*bufferB,*bufferC;

HANDLE Handle(int value) { return reinterpret_cast<HANDLE>(value); }
void Reset(int which)
{
    tracking=false;mode=which;nameCase=nameFrees=childCalls=chainDeletes=0;
    enters=leaves=waits=sleeps=closes=0;vmFreed=false;
    memset(childDeleted,0,sizeof(childDeleted));memset(children,0,sizeof(children));
    memset(&manager,0,sizeof(manager));memset(&lateManager,0,sizeof(lateManager));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));g_ChainManager=&manager;
    g_ScriptViewer=0;g_SecondaryActorReferences=0;g_SecondaryActorFiles=0;
    g_SecondaryMaster=0;g_SessionRetainedPool=0;
    g_SessionOwner43e4=g_SessionOwner43c4=g_SessionOwner4524=0;
    update=oldDraw=lateDraw=0;oldReferences=lateReferences=0;old43c4=late43c4=0;
    tableA=tableB=tableC=0;name0=name1=hiddenName=0;bufferA=bufferB=bufferC=0;
    viewer=new ScriptViewerLifetimeView;
}
char *Name() { char *p=static_cast<char *>(malloc(8));assert(p);return p; }
char **Table() { char **p=static_cast<char **>(calloc(2,sizeof(char *)));assert(p);return p; }
int __fastcall Callback(void *) { assert(false);return 1; }
ChainElement *Attach(ChainNode &head)
{
    ChainElement *p=new ChainElement;memset(p,0,sizeof(*p));
    p->flags=1;p->callback=Callback;p->link.element=p;p->link.previous=&head;
    p->link.next=head.next;if(head.next)head.next->previous=&p->link;head.next=&p->link;
    return p;
}
void ObserveChild(int which,void *pointer)
{
    if (!tracking) return;
    assert(mode==1 || mode==2);assert(which==++childCalls && pointer==children[which-1]);
    assert(!viewer->scriptNames);
    if (mode==2) { assert(which==1);g_SessionOwner43e4=0;throw 73; }
    assert(nameFrees==2 && chainDeletes==2 && enters==1 && !leaves);
    assert(g_MainRuntime.criticalDepth[0]==1);
    switch (which)
    {
    case 1:
        g_SessionOwner43e4=reinterpret_cast<void *>(0x44);
        g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(lateReferences);
        break;
    case 2:g_SecondaryActorReferences=0;break;
    case 3:g_SecondaryActorFiles=0;break;
    case 4:g_SecondaryMaster=0;g_SessionOwner43c4=late43c4;break;
    case 5:g_SessionOwner43c4=0;break;
    case 6:g_SessionRetainedPool=0;break;
    case 7:
        g_SessionOwner4524=0;viewer->vm.generatedVertices=bufferB;
        g_ScriptViewer=&otherViewer;break;
    }
}
void NameExamples()
{
    Reset(0);viewer->scriptNameCount=5;tracking=true;
    viewer->ClearScriptNames();assert(!nameFrees && viewer->scriptNameCount==5);
    tracking=false;delete viewer;

    Reset(0);nameCase=2;tableA=Table();name0=tableA[0]=Name();
    viewer->scriptNames=tableA;viewer->scriptNameCount=-3;tracking=true;
    viewer->ClearScriptNames();assert(nameFrees==1 && !viewer->scriptNames && viewer->scriptNameCount==-3);
    tracking=false;free(name0);delete viewer;

    Reset(0);nameCase=3;tableA=Table();tableB=Table();tableC=Table();
    name0=tableA[0]=Name();hiddenName=tableB[0]=Name();name1=tableB[1]=Name();
    viewer->scriptNames=tableA;viewer->scriptNameCount=1;tracking=true;
    viewer->ClearScriptNames();assert(nameFrees==3 && !viewer->scriptNames && viewer->scriptNameCount==2);
    assert(tableA[0]==name0); // The post-free slot clear used the replacement table.
    tracking=false;free(tableA);free(tableC);free(hiddenName);delete viewer;

    Reset(0);nameCase=4;tableA=Table();name0=tableA[0]=Name();name1=tableA[1]=Name();
    viewer->scriptNames=tableA;viewer->scriptNameCount=2;tracking=true;
    viewer->ClearScriptNames();assert(nameFrees==2 && !viewer->scriptNames && viewer->scriptNameCount==-7);
    tracking=false;free(name1);delete viewer;
}
void CompleteParent()
{
    Reset(1);
    children[0]=new SessionHostStorageView;g_SessionOwner43e4=children[0];
    oldReferences=new SessionReferencesLifetimePrefixView;lateReferences=new SessionReferencesLifetimePrefixView;
    children[1]=lateReferences;g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(oldReferences);
    children[2]=new SessionActorFilesStorageView;
    g_SecondaryActorFiles=reinterpret_cast<SecondaryHostFilesView *>(children[2]);
    children[3]=new SecondaryMasterView;g_SecondaryMaster=static_cast<SecondaryMasterView *>(children[3]);
    old43c4=new SessionVmOwner43c4View;late43c4=new SessionVmOwner43c4View;
    children[4]=late43c4;g_SessionOwner43c4=old43c4;
    children[5]=new SessionRetainedPoolStorageView;
    g_SessionRetainedPool=reinterpret_cast<SessionRetainedPoolPrefixView *>(children[5]);
    children[6]=new SessionVmOwner4524PrefixView;g_SessionOwner4524=children[6];
    update=viewer->updateChain=Attach(manager.updateHead.link);
    oldDraw=viewer->drawChain=Attach(manager.drawHead.link);lateDraw=Attach(lateManager.drawHead.link);
    tableA=Table();name0=tableA[0]=Name();viewer->scriptNames=tableA;viewer->scriptNameCount=1;
    bufferA=malloc(16);bufferB=malloc(16);bufferC=malloc(16);assert(bufferA && bufferB && bufferC);
    viewer->vm.generatedVertices=bufferA;viewer->worker.thread=Handle(1);
    viewer->worker.entry=reinterpret_cast<void *>(0x55);g_MainRuntime.flags=0x8000;
    tracking=true;viewer->~ScriptViewerLifetimeView();
    assert(childCalls==7 && chainDeletes==2 && vmFreed && waits==2 && sleeps==1 && closes==1);
    for(int i=0;i<7;++i)assert(childDeleted[i]);
    assert(!viewer->vm.generatedVertices && !viewer->worker.thread && !viewer->worker.entry);
    assert(g_ScriptViewer==&otherViewer && !manager.updateHead.link.next);
    assert(manager.drawHead.link.next==&oldDraw->link && !lateManager.drawHead.link.next);
    tracking=false;::operator delete(viewer);
    delete oldReferences;delete old43c4;
    UnregisterChainElement(&manager,oldDraw);free(bufferA);free(bufferC);
}
void EmptyParent()
{
    Reset(3);viewer->worker.stopRequested=7;viewer->worker.active=9;
    viewer->worker.entry=reinterpret_cast<void *>(11);tracking=true;
    viewer->~ScriptViewerLifetimeView();
    assert(!childCalls && !chainDeletes && !nameFrees && !waits && !closes);
    assert(!g_ScriptViewer && !viewer->vm.generatedVertices);
    assert(viewer->worker.stopRequested==7 && viewer->worker.active==9 &&
        viewer->worker.entry==reinterpret_cast<void *>(11));
    tracking=false;::operator delete(viewer);
}
void ExceptionParent()
{
    Reset(2);children[0]=new SessionHostStorageView;g_SessionOwner43e4=children[0];
    bufferA=malloc(16);bufferC=malloc(16);assert(bufferA && bufferC);
    viewer->vm.generatedVertices=bufferA;viewer->worker.thread=Handle(1);
    tracking=true;bool caught=false;
    try { viewer->~ScriptViewerLifetimeView(); }
    catch (int value) { caught=true;assert(value==73); }
    assert(caught && childCalls==1 && !childDeleted[0] && vmFreed);
    assert(waits==2 && sleeps==1 && closes==1);
    assert(g_ScriptViewer==reinterpret_cast<ScriptViewerStartupView *>(viewer));
    assert(!viewer->vm.generatedVertices && !viewer->worker.thread);
    tracking=false;::operator delete(children[0]);::operator delete(viewer);free(bufferC);
    g_ScriptViewer=0;
}
}

// Child construction/destruction boundaries. Parent construction now uses its
// maintained source. Actual embedded VM lifetimes still execute; no fixture
// body is used for the canonical linked comparison.
SessionHostStorageView::SessionHostStorageView() {memset(this,0,sizeof(*this));}
SessionHostStorageView::~SessionHostStorageView() {ObserveChild(1,this);}
SessionReferencesLifetimePrefixView::SessionReferencesLifetimePrefixView() {memset(this,0,sizeof(*this));}
SessionReferencesLifetimePrefixView::~SessionReferencesLifetimePrefixView() {ObserveChild(2,this);}
SessionActorFilesStorageView::SessionActorFilesStorageView() {memset(this,0,sizeof(*this));}
SessionActorFilesStorageView::~SessionActorFilesStorageView() {ObserveChild(3,this);}
SessionActorFileRecordView::SessionActorFileRecordView() {}
SessionActorFileRecordView::~SessionActorFileRecordView() {}
void __stdcall DestroySecondaryMaster(SecondaryMasterView *p) {ObserveChild(4,p);}
SessionVmOwner43c4View::~SessionVmOwner43c4View() {ObserveChild(5,this);}
SessionRetainedPoolStorageView::~SessionRetainedPoolStorageView() {ObserveChild(6,this);}
SessionVmOwner4524PrefixView::~SessionVmOwner4524PrefixView() {ObserveChild(7,this);}
int __fastcall ScriptViewerUpdateCallback(void *) {assert(false);return 1;}
int __fastcall ScriptViewerDrawCallback(void *) {assert(false);return 1;}

void __cdecl operator delete(void *pointer)
{
    if (tracking && pointer)
    {
        if (mode==1 && (pointer==update || pointer==lateDraw))
        {
            ChainElement *p=static_cast<ChainElement *>(pointer);
            assert(!p->callback && !p->link.next && !p->link.previous);++chainDeletes;
            if(pointer==update) {viewer->drawChain=lateDraw;g_MainRuntime.flags=0;}
        }
        for(int i=0;i<7;++i)if(pointer==children[i])
        {assert(mode==1 && childCalls>=i+1 && !childDeleted[i]);childDeleted[i]=true;}
    }
    free(pointer);
}
extern "C" void __cdecl FixtureFree(void *pointer)
{
    if (tracking && mode==0)
    {
        if(nameCase==2) {assert(pointer==tableA && !nameFrees);++nameFrees;}
        else if(nameCase==3)
        {
            if(pointer==name0) {assert(nameFrees++==0);viewer->scriptNames=tableB;viewer->scriptNameCount=2;}
            else if(pointer==name1) {assert(nameFrees++==1 && !tableB[0]);}
            else {assert(pointer==tableB && nameFrees++==2 && !tableB[0] && !tableB[1]);viewer->scriptNames=tableC;}
        }
        else if(nameCase==4)
        {
            if(pointer==name0) {assert(nameFrees++==0);viewer->scriptNameCount=-7;}
            else {assert(pointer==tableA && nameFrees++==1);}
        }
        else assert(false);
    }
    if (tracking && mode==1 && (pointer==name0 || pointer==tableA))
    {assert(!childCalls && !chainDeletes);assert(pointer==(nameFrees ? static_cast<void *>(tableA) : name0));++nameFrees;}
    if (tracking && (mode==1 || mode==2) && pointer==(mode==1 ? bufferB : bufferA))
    {
        assert(!vmFreed);vmFreed=true;
        if(mode==1) {assert(childCalls==7 && !g_ScriptViewer);g_ScriptViewer=&otherViewer;}
        else assert(childCalls==1 && g_ScriptViewer==reinterpret_cast<ScriptViewerStartupView *>(viewer));
        viewer->vm.generatedVertices=bufferC;viewer->worker.thread=Handle(2);
    }
    free(pointer);
}
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION critical)
{
    assert(tracking && mode==1 && critical==&g_MainRuntime.criticalSections[0]);
    assert(!enters++ && nameFrees==2 && !viewer->scriptNames);g_ChainManager=&lateManager;
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION)
{++leaves;assert(false);}
extern "C" DWORD WINAPI WaitForSingleObject(HANDLE thread,DWORD delay)
{
    assert(tracking && vmFreed && !viewer->vm.generatedVertices && delay==200);
    assert(viewer->worker.stopRequested==1 && viewer->worker.active==0);
    if(!waits++) {assert(thread==Handle(2));viewer->worker.thread=Handle(3);viewer->worker.stopRequested=0;viewer->worker.active=1;return WAIT_TIMEOUT;}
    assert(thread==Handle(4));viewer->worker.thread=Handle(5);return WAIT_OBJECT_0;
}
extern "C" void WINAPI Sleep(DWORD delay)
{
    assert(delay==1 && waits==1 && !sleeps++ && viewer->worker.thread==Handle(3));
    assert(viewer->worker.stopRequested==1 && viewer->worker.active==0);viewer->worker.thread=Handle(4);
}
extern "C" BOOL WINAPI CloseHandle(HANDLE thread)
{assert(thread==Handle(5) && waits==2 && !closes++);viewer->worker.thread=Handle(6);viewer->worker.entry=reinterpret_cast<void *>(7);return FALSE;}

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    NameExamples();CompleteParent();EmptyParent();ExceptionParent();
    puts("Script viewer name/chain/child/member/unwind lifetime examples passed");
    return 0;
}
