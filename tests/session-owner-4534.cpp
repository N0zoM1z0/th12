#include "SessionOwner4534Initialization.hpp"
#include "SessionLowerCleanup.hpp"
#include "MainRuntime.hpp"
#include "AnimationVmBindings.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *g_SessionOwner44f4,*g_SessionOwner4524,*g_SessionOwner4534,*g_SessionOwner43d4,*g_SessionOwner43c4;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
MainRuntimeView g_MainRuntime;
SessionSettingsPrefixView g_SessionSettings;
float g_AnimationTimeScale=1;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
// Uncalled callback identities and unrelated cleanup paths are test boundaries.
int __fastcall SessionOwner4534UpdateCallback(void *){assert(false);throw 90;}
int __fastcall SessionOwner4534DrawCallback(void *){assert(false);throw 91;}
int __fastcall SessionOwner4534AuxiliaryCallback(void *){assert(false);throw 92;}
int __stdcall AdjustSessionSettingValue(SessionSettingsPrefixView *,int){assert(false);throw 93;}
void __stdcall MarkMenuFileAnimations(RenderBatchView *,AnimationFileView *){assert(false);throw 94;}
VmBindingBlockView::~VmBindingBlockView(){assert(false);throw 95;}
namespace
{
union RawOwner {double align;unsigned char bytes[0x6c];} raw,snapshot;
ChainManagerView manager;
AnimationBindingListsView *renderer;
AnimationBindingVmView vm,related;
AnimationBindingNodeView rootNode,relatedNode;
SessionThreeChainOwner4534View *target;
float customScale=0.25f;
void *allocations[4];bool deleted[4];int allocationCount,allocationCalls,deleteCalls,failAllocation,cases;
bool tracking,createMode;
SessionThreeChainOwner4534View *Existing(){return reinterpret_cast<SessionThreeChainOwner4534View *>(raw.bytes);}
void *OriginalRoot(){return reinterpret_cast<void *>(0x12340000);}
void Reset(bool create,bool locks,bool initialized)
{
    tracking=false;for(int i=0;i<allocationCount;++i)free(allocations[i]);
    allocationCount=allocationCalls=deleteCalls=0;failAllocation=0;createMode=create;
    memset(&raw,0xa5,sizeof(raw));Existing()->updateChain=Existing()->drawChain=Existing()->auxiliaryChain=0;
    Existing()->animationId=0;Existing()->time.flags=initialized?0xa5a5a5a5u:0xa5a5a5a4u;Existing()->time.scale=&customScale;snapshot=raw;
    memset(&manager,0,sizeof(manager));g_ChainManager=&manager;
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));g_MainRuntime.flags=locks?0x8000:0;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);
    memset(&vm,0,sizeof(vm));memset(&related,0,sizeof(related));vm.id=7;vm.flags=0x22;related.flags=0x44;
    rootNode.vm=&vm;rootNode.next=0;relatedNode.vm=&related;relatedNode.next=0;vm.related=&relatedNode;
    renderer->first=&rootNode;renderer->second=0;g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    g_SessionOwner4534=OriginalRoot();target=create?0:Existing();
}
void CheckChain(ChainElement *element,int which)
{
    ChainCallback callbacks[]={SessionOwner4534UpdateCallback,SessionOwner4534DrawCallback,SessionOwner4534AuxiliaryCallback};
    int priorities[]={19,60,22};assert(element && element->priority==priorities[which] && element->callback==callbacks[which]);
    assert(element->context==target && !element->unknown0c && !element->auxiliaryCallback && element->flags==0xa5a5a5a5u);
    assert(element->link.element==element);
}
void Run(bool create,bool locks,bool initialized,int failedAllocation=0)
{
    Reset(create,locks,initialized);failAllocation=failedAllocation;tracking=true;
    bool caught=false;SessionThreeChainOwner4534View *returned=0;
    try{if(create)returned=CreateSessionOwner4534();else assert(!InitializeSessionOwner4534(target));}
    catch(int code){assert(code==51);caught=true;}
    tracking=false;assert(caught==(failedAllocation!=0));
    if(create && failedAllocation==1)
    {assert(!allocationCount && !target && !deleteCalls && g_SessionOwner4534==OriginalRoot());}
    else
    {
        int ownerOffset=create?1:0,chains=failedAllocation?failedAllocation-1-ownerOffset:3;
        assert(allocationCount==ownerOffset+chains && !deleteCalls);
        RawOwner expected;if(create)memset(&expected,0,sizeof(expected));else expected=snapshot;
        SessionThreeChainOwner4534View *want=reinterpret_cast<SessionThreeChainOwner4534View *>(expected.bytes);
        if(create)want->stateFlags=2;
        if(chains>=1){want->updateChain=static_cast<ChainElement *>(allocations[ownerOffset]);CheckChain(want->updateChain,0);assert(manager.updateHead.link.next==&want->updateChain->link && want->updateChain->link.previous==&manager.updateHead.link && !want->updateChain->link.next);}
        if(chains>=2){want->drawChain=static_cast<ChainElement *>(allocations[ownerOffset+1]);CheckChain(want->drawChain,1);assert(!want->drawChain->link.next);}
        if(chains==3)
        {
            want->auxiliaryChain=static_cast<ChainElement *>(allocations[ownerOffset+2]);CheckChain(want->auxiliaryChain,2);
            assert(manager.drawHead.link.next==&want->auxiliaryChain->link && want->auxiliaryChain->link.previous==&manager.drawHead.link);
            assert(want->auxiliaryChain->link.next==&want->drawChain->link && want->drawChain->link.previous==&want->auxiliaryChain->link);
            want->time.previous=-1;want->time.current=0;want->time.fraction=0;
            if(create || !initialized){want->time.flags|=1;want->time.scale=&g_AnimationTimeScale;}
        }
        else if(chains==2)assert(manager.drawHead.link.next==&want->drawChain->link && want->drawChain->link.previous==&manager.drawHead.link);
        if(memcmp(target,&expected,sizeof(*target)))
        {
            fprintf(stderr,"Owner snapshot: create=%d locks=%d initialized=%d allocationFailure=%d\n",create,locks,initialized,failedAllocation);
            for(unsigned int offset=0;offset<sizeof(*target);++offset)
                if(reinterpret_cast<unsigned char *>(target)[offset]!=expected.bytes[offset])
                    fprintf(stderr,"  offset %02x: actual %02x expected %02x\n",offset,reinterpret_cast<unsigned char *>(target)[offset],expected.bytes[offset]);
        }
        assert(!memcmp(target,&expected,sizeof(*target)));
        assert(g_SessionOwner4534==(create?static_cast<void *>(target):OriginalRoot()));
        if(create)assert(!memcmp(&raw,&snapshot,sizeof(raw)));
        if(!caught)
        {
            if(create)assert(returned==target);
            target->animationId=7;g_SessionOwner4534=reinterpret_cast<void *>(0x56780000);
            tracking=true;DestroySessionOwner4534(target);tracking=false;
            assert(deleteCalls==3 && !g_SessionOwner4534 && !target->animationId);
            assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
            assert(vm.flags==0x10000022 && related.flags==0x10000044);
        }
    }
    assert(!g_MainRuntime.criticalDepth[0]);DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);++cases;
}
}
void *operator new(size_t size)
{
    if(tracking){++allocationCalls;if(allocationCalls==failAllocation)throw 51;}
    void *p=malloc(size);if(!p)throw std::bad_alloc();memset(p,0xa5,size);
    if(tracking)
    {
        assert(allocationCount<4);allocations[allocationCount]=p;deleted[allocationCount++]=false;
        if(createMode && allocationCount==1){assert(size==0x6c);target=static_cast<SessionThreeChainOwner4534View *>(p);}
        else
        {
            assert(size==0x24 && target);
            // Publication precedes the first chain allocation; timer changes
            // must wait until all three registrations complete.
            assert(g_SessionOwner4534==(createMode?static_cast<void *>(target):OriginalRoot()));
            assert(target->time.previous==(createMode?0:reinterpret_cast<SessionThreeChainOwner4534View *>(snapshot.bytes)->time.previous));
        }
    }
    return p;
}
void operator delete(void *p)
{
    if(!p)return;
    for(int i=0;i<allocationCount;++i)if(allocations[i]==p){assert(!deleted[i]);deleted[i]=true;++deleteCalls;return;}
    free(p);
}
int main()
{
    _set_error_mode(_OUT_TO_STDERR);_set_abort_behavior(0,_CALL_REPORTFAULT);
    renderer=static_cast<AnimationBindingListsView *>(calloc(1,sizeof(*renderer)));assert(renderer);
    for(int locks=0;locks<2;++locks)
    {
        Run(true,locks!=0,false);for(int f=1;f<=4;++f)Run(true,locks!=0,false,f);
        for(int initialized=0;initialized<2;++initialized)
        {Run(false,locks!=0,initialized!=0);for(int f=1;f<=3;++f)Run(false,locks!=0,initialized!=0,f);}
    }
    tracking=false;for(int i=0;i<allocationCount;++i)free(allocations[i]);free(renderer);
    printf("Session owner4534 protocols passed (%d cases)\n",cases);return 0;
}
