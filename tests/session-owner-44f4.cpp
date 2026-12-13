#include "SessionOwner44f4Initialization.hpp"
#include "RuntimeSessionUpdate.hpp"
#include "SessionLowerCleanup.hpp"
#include "ErrorLog.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *g_SessionOwner44f4,*g_SessionOwner4524,*g_SessionOwner4534,*g_SessionOwner43d4,*g_SessionOwner43c4;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
MainRuntimeView g_MainRuntime;
ErrorLogBufferView g_RuntimeLog;
SessionSettingsPrefixView g_SessionSettings;
float g_AnimationTimeScale=1;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
const char g_GameplayBulletAnimationFile[]="bullet.anm";
const char g_SessionOwner44f4LoadError[]="laser configuration failure\r\n";
// Uncalled callback identities and unrelated cleanup methods are explicit
// observation boundaries. Their implementations receive no runtime evidence.
void __stdcall ReleaseSecondaryAnimation(AnimationVmId){assert(false);throw 92;}
int __stdcall AdjustSessionSettingValue(SessionSettingsPrefixView *,int){assert(false);throw 93;}
void __stdcall MarkMenuFileAnimations(RenderBatchView *,AnimationFileView *){assert(false);throw 94;}
VmBindingBlockView::~VmBindingBlockView(){assert(false);throw 95;}
namespace
{
union RawOwner {double align;unsigned char bytes[0x490];} raw,snapshot;
ChainManagerView managers[2];AnimationDocumentView document;
RuntimeSessionUpdateView session;
SessionListOwner44f4View *target;
void *allocations[4];bool deleted[4];int allocationCount,allocationCalls,deleteCalls,failAllocation,acquireCalls,cases;
bool tracking,createMode,failLoad,throwLoad,replaceRoot;
SessionListOwner44f4View *Existing(){return reinterpret_cast<SessionListOwner44f4View *>(raw.bytes);}
void *OriginalRoot(){return reinterpret_cast<void *>(0x12340000);}
void *ReplacementRoot(){return reinterpret_cast<void *>(0x56780000);}
void Reset(bool create,bool locks)
{
    tracking=false;for(int i=0;i<allocationCount;++i)free(allocations[i]);
    allocationCount=allocationCalls=deleteCalls=acquireCalls=0;failAllocation=0;
    createMode=create;failLoad=throwLoad=replaceRoot=false;
    memset(&raw,0xa5,sizeof(raw));Existing()->updateChain=Existing()->drawChain=0;Existing()->sentinel.next=0;
    memset(managers,0,sizeof(managers));g_ChainManager=&managers[0];
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));g_MainRuntime.flags=locks?0x8000:0;
    memset(&session,0,sizeof(session));g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&session);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);InitializeCriticalSection(&g_MainRuntime.criticalSections[3]);
    memset(&g_RuntimeLog,0xa5,sizeof(g_RuntimeLog));g_RuntimeLog.buffer.text[0]=0;
    g_RuntimeLog.buffer.end=g_RuntimeLog.buffer.text;g_RuntimeLog.hasError=0x73;
    g_SessionOwner44f4=OriginalRoot();g_RenderBatch=reinterpret_cast<RenderBatchView *>(0x11223344);
    target=create?0:Existing();snapshot=raw;
}
void CheckChain(ChainElement *element,bool draw)
{
    assert(element && element->priority==(draw?29:20));
    assert(element->callback==(draw?SessionOwner44f4DrawCallback:SessionOwner44f4UpdateCallback));
    assert(element->context==target && !element->unknown0c && !element->auxiliaryCallback);
    assert(element->flags==0xa5a5a5a5u && element->link.element==element && !element->link.next);
    ChainNode *head=draw?&g_ChainManager->drawHead.link:&g_ChainManager->updateHead.link;
    assert(head->next==&element->link && element->link.previous==head);
}
void Finish()
{
    assert(g_RuntimeLog.hasError==0x73 && !g_MainRuntime.criticalDepth[0] && !g_MainRuntime.criticalDepth[3]);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);DeleteCriticalSection(&g_MainRuntime.criticalSections[3]);++cases;
}
void Run(bool create,bool locks,bool replace,int failedAllocation=0,bool failedResource=false,bool throwing=false)
{
    Reset(create,locks);replaceRoot=replace;failAllocation=failedAllocation;failLoad=failedResource;throwLoad=throwing;
    tracking=true;int result=0;bool caught=false;SessionListOwner44f4View *returned=0;
    try{if(create)returned=CreateSessionOwner44f4();else result=InitializeSessionOwner44f4(target);}
    catch(int code){assert(code==(throwing?61:51));caught=true;}
    tracking=false;
    assert(caught==(throwing || failedAllocation!=0));
    if(create && failedAllocation==1)
    {assert(!allocationCount && !acquireCalls && !deleteCalls && g_SessionOwner44f4==OriginalRoot());Finish();return;}
    int ownerOffset=create?1:0;
    int chains=failedResource || throwing?0:failedAllocation?failedAllocation-1-ownerOffset:2;
    assert(acquireCalls==1 && allocationCount==ownerOffset+chains);
    RawOwner expected;if(create)memset(&expected,0,sizeof(expected));else expected=snapshot;
    SessionListOwner44f4View *want=reinterpret_cast<SessionListOwner44f4View *>(expected.bytes);
    if(create)want->serial=0x10000;
    if(!throwing)want->file=failedResource?0:&document;
    if(chains>=1){want->updateChain=static_cast<ChainElement *>(allocations[ownerOffset]);CheckChain(want->updateChain,false);}
    if(chains==2){want->drawChain=static_cast<ChainElement *>(allocations[ownerOffset+1]);CheckChain(want->drawChain,true);want->last=&target->sentinel;}
    assert(!memcmp(target,&expected,sizeof(expected)));
    if(create)assert(!memcmp(&raw,&snapshot,sizeof(raw)));
    if(failedResource && !throwing)
    {
        assert(!strcmp(g_RuntimeLog.buffer.text,g_SessionOwner44f4LoadError));
        if(create){assert(!returned && deleteCalls==1 && deleted[0] && !g_SessionOwner44f4);}
        else assert(result==-1 && !deleteCalls);
    }
    else assert(!g_RuntimeLog.buffer.text[0] && !deleteCalls);
    if(!(create && failedResource && !throwing))
        assert(g_SessionOwner44f4==(replace?ReplacementRoot():create?static_cast<void *>(target):OriginalRoot()));
    if(!caught && !failedResource)
    {
        if(create)assert(returned==target);else assert(!result);
        tracking=true;DestroySessionOwner44f4(target);tracking=false;
        assert(deleteCalls==2 && !g_SessionOwner44f4);
        assert(!g_ChainManager->updateHead.link.next && !g_ChainManager->drawHead.link.next);
    }
    Finish();
}
// Use real cleanup with two independently allocated intrusive list nodes. The
// virtual release runs before unlinking; the next pointer is captured first.
SessionOwnedNodeView *released[2];int releaseCount;
class TestNode
{
public:
    virtual void Slot00(){assert(false);}
    virtual void Slot04(){assert(false);}
    virtual void Slot08(){assert(false);}
    virtual void Slot0c(){assert(false);}
    virtual void Release()
    {
        SessionOwnedNodeView *node=reinterpret_cast<SessionOwnedNodeView *>(this);
        assert(releaseCount<2 && node==released[releaseCount]);
        assert(previous->next==node);++releaseCount;
    }
    SessionOwnedNodeView *previous,*next;
};
void ListCleanup(bool locks)
{
    Reset(false,locks);memset(&raw,0,sizeof(raw));
    SessionOwnedNodeView head;memset(&head,0,sizeof(head));
    // Heap nodes are observed by the test allocator, which retains freed bytes.
    tracking=true;TestNode *first=new TestNode,*second=new TestNode;tracking=false;
    SessionOwnedNodeView *a=reinterpret_cast<SessionOwnedNodeView *>(first),*b=reinterpret_cast<SessionOwnedNodeView *>(second);
    head.next=a;first->previous=&head;first->next=b;second->previous=a;second->next=0;
    target=Existing();target->sentinel.next=reinterpret_cast<LaserDataInf *>(a);
    released[0]=a;released[1]=b;releaseCount=0;g_SessionOwner44f4=ReplacementRoot();
    tracking=true;DestroySessionOwner44f4(target);tracking=false;
    assert(releaseCount==2 && deleteCalls==2 && !head.next && !g_SessionOwner44f4);Finish();
}

int laserUnlinkCalls,laserUpdateCalls,laserDrawCalls;
class TestLaserNode : public LaserDataInf
{
public:
    int removeOnUpdate;
    TestLaserNode():removeOnUpdate(0){}
    virtual int Slot08(){++laserUpdateCalls;return removeOnUpdate;}
    virtual int Slot0c(){++laserDrawCalls;return 0;}
    virtual int Unlink(){++laserUnlinkCalls;return LaserDataInf::Unlink();}
};
TestLaserNode *NewLaserNode()
{
    tracking=false;
    TestLaserNode *node=new TestLaserNode;
    return node;
}
void LinkLaserNodes(TestLaserNode **nodes,int count)
{
    SessionListOwner44f4View *owner=Existing();
    owner->sentinel.next=count?nodes[0]:0;
    owner->last=count?nodes[count-1]:&owner->sentinel;
    owner->count=count;
    LaserDataInf *previous=&owner->sentinel;
    for(int i=0;i<count;++i)
    {
        nodes[i]->previous=previous;
        nodes[i]->next=i+1<count?nodes[i+1]:0;
        previous->next=nodes[i];
        previous=nodes[i];
    }
}
void ResetLaserCounters()
{laserUnlinkCalls=laserUpdateCalls=laserDrawCalls=0;}
void UpdateNodeRemovalAndTimer()
{
    Reset(false,false);ResetLaserCounters();
    TestLaserNode *nodes[4]={NewLaserNode(),NewLaserNode(),NewLaserNode(),NewLaserNode()};
    nodes[0]->tweens[0].unknown00c=1;
    nodes[1]->transitionState=1;
    nodes[2]->removeOnUpdate=1;
    nodes[3]->firstTime.current=5;nodes[3]->firstTime.fraction=0.25f;
    nodes[3]->firstTime.scale=&g_AnimationTimeScale;
    g_AnimationTimeScale=1.0f;
    LinkLaserNodes(nodes,4);
    assert(UpdateSessionOwner44f4Nodes(Existing())==1);
    assert(Existing()->count==1 && Existing()->sentinel.next==nodes[3] && Existing()->last==nodes[3]);
    assert(nodes[3]->previous==&Existing()->sentinel && !nodes[3]->next);
    assert(laserUnlinkCalls==3 && laserUpdateCalls==2);
    assert(nodes[3]->firstTime.previous==5 && nodes[3]->firstTime.current==6);
    assert(nodes[3]->firstTime.fraction==1.25f && nodes[3]->tweens[0].unknown00d==1);
    delete nodes[3];Finish();
}
void UpdateFractionalTimer()
{
    Reset(false,false);ResetLaserCounters();
    TestLaserNode *node=NewLaserNode();node->firstTime.current=7;
    node->firstTime.fraction=0.25f;node->firstTime.scale=&g_AnimationTimeScale;
    g_AnimationTimeScale=0.5f;TestLaserNode *nodes[]={node};LinkLaserNodes(nodes,1);
    assert(UpdateSessionOwner44f4Nodes(Existing())==1);
    assert(Existing()->count==1 && Existing()->last==node);
    assert(node->firstTime.previous==7 && node->firstTime.current==0);
    assert(node->firstTime.fraction==0.75f && node->tweens[0].unknown00d==1);
    // The lower bound is the rounded float promoted to double, not 0.99 as a double.
    const float scales[]={0.99f,0.995f,1.01f};
    for(int i=0;i<3;++i)
    {
        node->firstTime.current=7;node->firstTime.fraction=0.25f;
        node->tweens[0].unknown00c=0xff;
        g_AnimationTimeScale=scales[i];
        assert(UpdateSessionOwner44f4Nodes(Existing())==1);
        assert(node->tweens[0].unknown00c==0 && Existing()->count==1);
        assert(node->firstTime.previous==7);
        assert(node->firstTime.current==(i==1?8:1));
        assert(node->firstTime.fraction==(i==1?1.25f:scales[i]+0.25f));
    }
    delete node;Finish();
}
void DrawNodeIteration()
{
    Reset(false,false);ResetLaserCounters();
    TestLaserNode *nodes[3]={NewLaserNode(),NewLaserNode(),NewLaserNode()};
    nodes[0]->transitionState=1;LinkLaserNodes(nodes,3);
    assert(DrawSessionOwner44f4Nodes(Existing())==1);
    assert(laserDrawCalls==2 && Existing()->count==3 && Existing()->last==nodes[2]);
    for(int i=0;i<3;++i)delete nodes[i];Finish();
}
void CallbackPauseAndGates()
{
    Reset(false,false);ResetLaserCounters();
    TestLaserNode *node=NewLaserNode();node->firstTime.current=3;
    node->firstTime.fraction=0.5f;node->firstTime.scale=&g_AnimationTimeScale;
    TestLaserNode *nodes[]={node};LinkLaserNodes(nodes,1);
    g_AnimationTimeScale=1.0f;
    session.stateFlags=0x407; // The lifetime word at +0 is not the callback gate.
    session.flags=1;
    assert(SessionOwner44f4UpdateCallback(Existing())==1 && node->firstTime.current==3 && !laserUpdateCalls);
    session.flags=4;
    assert(SessionOwner44f4UpdateCallback(Existing())==1 && node->firstTime.current==3 && !laserUpdateCalls);
    session.flags=0x400;
    assert(SessionOwner44f4UpdateCallback(Existing())==1 && node->firstTime.current==3 && !laserUpdateCalls);
    session.flags=2;
    assert(SessionOwner44f4UpdateCallback(Existing())==1);
    assert(node->firstTime.previous==3 && node->firstTime.current==0);
    assert(node->firstTime.fraction==0.5f && node->tweens[0].unknown00d==1);
    assert(g_AnimationTimeScale==1.0f && laserUpdateCalls==1);
    session.flags=0;
    node->firstTime.current=8;node->firstTime.fraction=0.0f;
    assert(SessionOwner44f4UpdateCallback(Existing())==1 && node->firstTime.current==9);
    session.flags=4;
    assert(SessionOwner44f4DrawCallback(Existing())==1 && !laserDrawCalls);
    session.flags=0;
    assert(SessionOwner44f4DrawCallback(Existing())==1 && laserDrawCalls==1);
    delete node;Finish();
}
}
void *operator new(size_t size)
{
    if(tracking){++allocationCalls;if(allocationCalls==failAllocation)throw 51;}
    void *p=malloc(size);if(!p)throw std::bad_alloc();memset(p,0xa5,size);
    if(tracking){assert(allocationCount<4);allocations[allocationCount]=p;deleted[allocationCount++]=false;
        if(createMode && allocationCount==1){assert(size==0x490);target=static_cast<SessionListOwner44f4View *>(p);}}
    return p;
}
void operator delete(void *p)
{
    if(!p)return;
    for(int i=0;i<allocationCount;++i)if(allocations[i]==p){assert(!deleted[i]);deleted[i]=true;++deleteCalls;return;}
    free(p);
}
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int slot,const char *file)
{
    assert(this==reinterpret_cast<RenderBatchView *>(0x11223344) && slot==6 && !strcmp(file,"bullet.anm"));++acquireCalls;
    if(createMode)
    {
        RawOwner expected;memset(&expected,0,sizeof(expected));reinterpret_cast<SessionListOwner44f4View *>(expected.bytes)->serial=0x10000;
        assert(g_SessionOwner44f4==target && !memcmp(target,&expected,sizeof(expected)));
    }
    if(replaceRoot){g_SessionOwner44f4=ReplacementRoot();g_ChainManager=&managers[1];}
    if(throwLoad)throw 61;return failLoad?0:&document;
}
int main()
{
    _set_error_mode(_OUT_TO_STDERR);
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    for(int locks=0;locks<2;++locks)
    {
        for(int create=0;create<2;++create)
        {
            Run(create!=0,locks!=0,false);Run(create!=0,locks!=0,true);
            Run(create!=0,locks!=0,false,0,true);Run(create!=0,locks!=0,true,0,true);
            Run(create!=0,locks!=0,true,0,false,true);
            for(int failure=1;failure<=(create?3:2);++failure)Run(create!=0,locks!=0,false,failure);
        }
        ListCleanup(locks!=0);
    }
    UpdateNodeRemovalAndTimer();
    UpdateFractionalTimer();
    DrawNodeIteration();
    CallbackPauseAndGates();
    tracking=false;for(int i=0;i<allocationCount;++i)free(allocations[i]);
    printf("Session owner44f4 protocols passed (%d cases)\n",cases);return 0;
}
