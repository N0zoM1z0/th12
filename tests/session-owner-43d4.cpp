#include "SessionOwner43d4Initialization.hpp"
#include "ErrorLog.hpp"
#include "MainRuntime.hpp"
#include "VmBindings.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *g_SessionOwner43d4;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
MainRuntimeView g_MainRuntime;
ErrorLogBufferView g_RuntimeLog;
const char g_GameplayBulletAnimationFile[]="bullet.anm";
const char g_SessionOwner43d4LoadError[]="screen configuration failure\r\n";
// Fail-fast link boundaries for unrelated methods in the shared cleanup TU.
void *g_SessionOwner44f4,*g_SessionOwner4524,*g_SessionOwner4534,*g_SessionOwner43c4;
SessionSettingsPrefixView g_SessionSettings;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
void __stdcall ReleaseSecondaryAnimation(AnimationVmId){assert(false);throw 91;}
int __stdcall AdjustSessionSettingValue(SessionSettingsPrefixView *,int){assert(false);throw 92;}
VmBindingBlockView::~VmBindingBlockView(){assert(false);throw 93;}
namespace
{
const size_t RendererBytes=0x8856c4;
struct Vm {unsigned char before[0x3f8];AnimationFileView *file;unsigned char middle[0x47c-0x3fc];unsigned int flags;} vms[2],wantedVms[2];
struct Node {Vm *vm;Node *next;} nodes[2];
unsigned char *renderers[2],*wantedRenderers[2];
struct OwnerStorage {unsigned char before[16];SessionFileOwner43d4View *value;unsigned char after[16];};
union RawOwner {double align;unsigned char bytes[0x24];} raw,wantedRaw;
ChainManagerView managers[2],wantedManagers[2];ChainElement previous[2][2],wantedPrevious[2][2];
AnimationDocumentView documents[2];
ErrorLogBufferView wantedLog;
void *allocated[8];bool deleted[8];int allocationCount,allocationCalls,deleteCalls,failAllocation,acquireCalls,cases;
bool tracking,createMode,failLoad,throwLoad,replaceRoot;int selectedManager;
SessionFileOwner43d4View *target;
SessionFileOwner43d4View *Existing(){return reinterpret_cast<SessionFileOwner43d4View *>(raw.bytes);}
void Cleanup()
{
    tracking=false;for(int i=0;i<allocationCount;++i)free(allocated[i]);allocationCount=allocationCalls=deleteCalls=0;
}
void Setup(bool create,bool locks=false,int manager=0)
{
    Cleanup();memset(&raw,0xa5,sizeof(raw));memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    g_MainRuntime.flags=locks?0x8000:0;InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);InitializeCriticalSection(&g_MainRuntime.criticalSections[3]);
    memset(managers,0,sizeof(managers));memset(previous,0,sizeof(previous));
    for(int i=0;i<2;++i)
    {
        managers[i].updateHead.link.next=&previous[i][0].link;previous[i][0].priority=25;previous[i][0].link.element=&previous[i][0];previous[i][0].link.previous=&managers[i].updateHead.link;
        managers[i].drawHead.link.next=&previous[i][1].link;previous[i][1].priority=32;previous[i][1].link.element=&previous[i][1];previous[i][1].link.previous=&managers[i].drawHead.link;
        memset(renderers[i],0xa5,RendererBytes);nodes[i].vm=&vms[i];nodes[i].next=0;
        *reinterpret_cast<Node **>(renderers[i]+0x8856b8)=&nodes[i];*reinterpret_cast<Node **>(renderers[i]+0x8856c0)=0;
        memset(&vms[i],0xa5,sizeof(vms[i]));vms[i].file=0;vms[i].flags=0x22;
    }
    selectedManager=manager;g_ChainManager=&managers[manager];g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderers[0]);
    Existing()->updateChain=&previous[0][0];Existing()->drawChain=&previous[0][1];Existing()->file=&documents[1];
    g_SessionOwner43d4=reinterpret_cast<void *>(0x12340000);target=create?0:Existing();
    memset(&g_RuntimeLog,0xa5,sizeof(g_RuntimeLog));g_RuntimeLog.buffer.text[0]=0;g_RuntimeLog.buffer.end=g_RuntimeLog.buffer.text;g_RuntimeLog.hasError=0x73;
    acquireCalls=0;failAllocation=0;failLoad=throwLoad=replaceRoot=false;tracking=false;createMode=create;
}
void Snapshot()
{
    wantedRaw=raw;wantedLog=g_RuntimeLog;memcpy(wantedManagers,managers,sizeof(managers));memcpy(wantedPrevious,previous,sizeof(previous));memcpy(wantedVms,vms,sizeof(vms));
    for(int i=0;i<2;++i)memcpy(wantedRenderers[i],renderers[i],RendererBytes);
}
void Check()
{
    assert(!memcmp(vms,wantedVms,sizeof(vms)) && !memcmp(&g_RuntimeLog,&wantedLog,sizeof(g_RuntimeLog)));
    for(int i=0;i<2;++i)assert(!memcmp(renderers[i],wantedRenderers[i],RendererBytes));
    assert(!g_MainRuntime.criticalDepth[0] && !g_MainRuntime.criticalDepth[3]);
}
void FinishCase(){DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);DeleteCriticalSection(&g_MainRuntime.criticalSections[3]);++cases;}
void ExpectedNode(ChainElement *element,bool draw)
{
    int m=replaceRoot?1:selectedManager;ChainElement expected;memset(&expected,0xa5,sizeof(expected));
    expected.flags=0xa5a5a5a5u;expected.priority=draw?33:24;expected.callback=draw?SessionOwner43d4DrawCallback:SessionOwner43d4UpdateCallback;
    expected.unknown0c=expected.auxiliaryCallback=0;expected.context=target;expected.link.element=element;
    expected.link.previous=draw?&previous[m][1].link:&managers[m].updateHead.link;
    expected.link.next=draw?0:&previous[m][0].link;
    assert(!memcmp(&expected,element,sizeof(expected)));
}
void Success(bool create,bool locks=false,bool replace=false,int allocationFailure=0)
{
    Setup(create,locks);replaceRoot=replace;failAllocation=allocationFailure;Snapshot();tracking=true;
    SessionFileOwner43d4View *result=0;bool caught=false;
    try{if(create)result=CreateSessionOwner43d4();else assert(InitializeSessionOwner43d4(target)==0);}catch(int code){assert(code==51);caught=true;}
    tracking=false;assert(caught==(allocationFailure!=0));
    if(create && allocationFailure==1)
    {assert(!target && !allocationCount && !acquireCalls && !deleteCalls && g_SessionOwner43d4==reinterpret_cast<void *>(0x12340000));Check();FinishCase();return;}
    int ownerOffset=create?1:0;
    int successful=allocationFailure?allocationFailure-1-ownerOffset:2;
    int m=replace?1:0;
    assert(acquireCalls==1 && !deleteCalls && allocationCount==ownerOffset+successful);
    if(create && !caught)assert(result==target);
    RawOwner expected;if(create)memset(&expected,0,sizeof(expected));else expected=wantedRaw;
    SessionFileOwner43d4View *wanted=reinterpret_cast<SessionFileOwner43d4View *>(expected.bytes);
    if(create)wanted->stateFlags=2;
    wanted->file=&documents[0];
    if(successful>=1)
    {
        ChainElement *update=static_cast<ChainElement *>(allocated[ownerOffset]);wanted->updateChain=update;ExpectedNode(update,false);
        wantedManagers[m].updateHead.link.next=&update->link;wantedPrevious[m][0].link.previous=&update->link;
    }
    if(successful>=2)
    {
        ChainElement *draw=static_cast<ChainElement *>(allocated[ownerOffset+1]);wanted->drawChain=draw;ExpectedNode(draw,true);
        wantedPrevious[m][1].link.next=&draw->link;
    }
    assert(!memcmp(target,&expected,sizeof(expected)));if(create)assert(!memcmp(&raw,&wantedRaw,sizeof(raw)));
    assert(!memcmp(managers,wantedManagers,sizeof(managers)) && !memcmp(previous,wantedPrevious,sizeof(previous)));
    assert(g_SessionOwner43d4==(replace?reinterpret_cast<void *>(0x56780000):create?static_cast<void *>(target):reinterpret_cast<void *>(0x12340000)));
    Check();FinishCase();
}
void FailedResource(bool create,bool locks=false,bool replace=false,bool fullLog=false,bool throwing=false)
{
    Setup(create,locks);replaceRoot=replace;failLoad=true;throwLoad=throwing;
    if(fullLog){memset(g_RuntimeLog.buffer.text,'X',8190);g_RuntimeLog.buffer.text[8190]=0;g_RuntimeLog.buffer.end=g_RuntimeLog.buffer.text+8190;}
    Snapshot();tracking=true;SessionFileOwner43d4View *result=0;int status=0;bool caught=false;
    try{if(create)result=CreateSessionOwner43d4();else status=InitializeSessionOwner43d4(target);}catch(int code){assert(code==61);caught=true;}
    tracking=false;assert(caught==throwing && acquireCalls==1 && allocationCount==(create?1:0));
    RawOwner expected;if(create)memset(&expected,0,sizeof(expected));else expected=wantedRaw;
    SessionFileOwner43d4View *wanted=reinterpret_cast<SessionFileOwner43d4View *>(expected.bytes);if(create)wanted->stateFlags=2;
    if(!throwing)
    {
        wanted->file=0;
        if(!fullLog)
        {strcpy(wantedLog.buffer.text,g_SessionOwner43d4LoadError);wantedLog.buffer.end=g_RuntimeLog.buffer.text+strlen(g_SessionOwner43d4LoadError);}
        if(create)
        {assert(!result && deleteCalls==1 && deleted[0]);wantedVms[replace?1:0].flags|=0x10000000;assert(!g_SessionOwner43d4);}
        else {assert(status==-1 && !deleteCalls);assert(g_SessionOwner43d4==(replace?reinterpret_cast<void *>(0x56780000):reinterpret_cast<void *>(0x12340000)));}
    }
    else {assert(!deleteCalls);assert(g_SessionOwner43d4==(replace?reinterpret_cast<void *>(0x56780000):create?static_cast<void *>(target):reinterpret_cast<void *>(0x12340000)));}
    assert(!memcmp(target,&expected,sizeof(expected)));
    assert(!memcmp(managers,wantedManagers,sizeof(managers)) && !memcmp(previous,wantedPrevious,sizeof(previous)));
    Check();FinishCase();
}
void DestructionAfterSuccess(bool locks,bool replace)
{
    Setup(true,locks);replaceRoot=replace;Snapshot();tracking=true;SessionFileOwner43d4View *self=CreateSessionOwner43d4();
    tracking=false;assert(self==target && allocationCount==3);
    int m=replace?1:0;vms[m].file=reinterpret_cast<AnimationFileView *>(&documents[0]);wantedVms[m].file=vms[m].file;wantedVms[m].flags|=0x10000000;
    tracking=true;delete self;tracking=false;
    assert(deleteCalls==3 && deleted[0] && deleted[1] && deleted[2] && !g_SessionOwner43d4);
    assert(!memcmp(managers,wantedManagers,sizeof(managers)) && !memcmp(previous,wantedPrevious,sizeof(previous)));
    Check();FinishCase();
}
}
void *operator new(size_t size)
{
    if(tracking){assert(size==0x24);++allocationCalls;if(allocationCalls==failAllocation)throw 51;}
    void *p=malloc(size);if(!p)throw std::bad_alloc();memset(p,0xa5,size);
    if(tracking){assert(allocationCount<8);allocated[allocationCount]=p;deleted[allocationCount++]=false;if(createMode && allocationCount==1)target=static_cast<SessionFileOwner43d4View *>(p);}
    return p;
}
void operator delete(void *p)
{
    if(!p)return;
    for(int i=0;i<allocationCount;++i)if(allocated[i]==p){assert(!deleted[i]);deleted[i]=true;++deleteCalls;return;}
    free(p);
}
// Resource acquisition is the explicit observation boundary. All initialization,
// logging, registration, removal, invalidation and cleanup below it are real source.
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int index,const char *filename)
{
    assert(this==reinterpret_cast<RenderBatchView *>(renderers[0]) && index==6 && !strcmp(filename,"bullet.anm"));++acquireCalls;
    if(createMode){assert(g_SessionOwner43d4==target);RawOwner expected;memset(&expected,0,sizeof(expected));reinterpret_cast<SessionFileOwner43d4View *>(expected.bytes)->stateFlags=2;assert(!memcmp(target,&expected,sizeof(expected)));}
    if(replaceRoot){g_SessionOwner43d4=reinterpret_cast<void *>(0x56780000);g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderers[1]);g_ChainManager=&managers[1];}
    if(throwLoad)throw 61;return failLoad?0:&documents[0];
}
int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    for(int i=0;i<2;++i){renderers[i]=static_cast<unsigned char *>(malloc(RendererBytes));wantedRenderers[i]=static_cast<unsigned char *>(malloc(RendererBytes));assert(renderers[i] && wantedRenderers[i]);}
    for(int locks=0;locks<2;++locks)
    {
        Success(false,locks!=0);Success(true,locks!=0);Success(false,locks!=0,true);Success(true,locks!=0,true);
        for(int failure=1;failure<=2;++failure)Success(false,locks!=0,false,failure);
        for(int failure=1;failure<=3;++failure)Success(true,locks!=0,false,failure);
        FailedResource(false,locks!=0);FailedResource(true,locks!=0);FailedResource(false,locks!=0,true);FailedResource(true,locks!=0,true);
        FailedResource(false,locks!=0,false,true);FailedResource(true,locks!=0,false,true);
        FailedResource(false,locks!=0,false,false,true);FailedResource(true,locks!=0,true,false,true);
        DestructionAfterSuccess(locks!=0,false);DestructionAfterSuccess(locks!=0,true);
    }
    ChainCallback update=SessionOwner43d4UpdateCallback,draw=SessionOwner43d4DrawCallback;
    assert(update!=draw && update(0)==1 && draw(reinterpret_cast<void *>(0x12345678))==1);++cases;
    Cleanup();for(int i=0;i<2;++i){free(renderers[i]);free(wantedRenderers[i]);}
    printf("Session owner43d4 protocols passed (%d cases)\n",cases);return 0;
}
