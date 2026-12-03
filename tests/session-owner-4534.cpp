#include "SessionOwner4534Initialization.hpp"
#include "SessionLowerCleanup.hpp"
#include "MainRuntime.hpp"
#include "AnimationVmBindings.hpp"
#include "SecondaryEndingController.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryActorServices.hpp"
#include "AsciiSceneLifetime.hpp"
#include <stdarg.h>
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
int __stdcall AdjustSessionSettingValue(SessionSettingsPrefixView *,int){assert(false);throw 93;}
void __stdcall MarkMenuFileAnimations(RenderBatchView *,AnimationFileView *){assert(false);throw 94;}
VmBindingBlockView::~VmBindingBlockView(){assert(false);throw 95;}

AsciiSceneView *g_AsciiScene;
SecondaryMasterView *g_SecondaryMaster;
namespace
{
struct AsciiOptionsTestView {unsigned int value124,font,value128,value12c;};
struct AsciiDrawRecord
{
    char text[128]; CameraVector position; int font,value128,mode,alignment;
    int color; float scaleX,scaleY;
};
union RawAsciiScene {double align;unsigned char bytes[sizeof(AsciiSceneView)];};
union RawSecondaryMaster {double align;unsigned char bytes[sizeof(SecondaryMasterView)];};
union RawSecondaryActor {double align;unsigned char bytes[sizeof(SecondaryActorConstructionView)];};
union RawController {double align;unsigned char bytes[0x6c];};
RawAsciiScene rawAscii; RawSecondaryMaster rawMaster; RawSecondaryActor rawActor;
RawController rawController;
SecondaryMasterActorNodeView actorNode;
AsciiDrawRecord drawRecords[8]; int drawCount,groupedValue,groupedCount;
CameraVector groupedPosition;
unsigned int expectedActorId,expectedVmId;
SecondaryEndingControllerView *Controller()
{return reinterpret_cast<SecondaryEndingControllerView *>(rawController.bytes);}
AsciiOptionsTestView &Options()
{return *reinterpret_cast<AsciiOptionsTestView *>(g_AsciiScene->unknown18f94);}
SecondaryActorConstructionView *TestActor()
{return reinterpret_cast<SecondaryActorConstructionView *>(rawActor.bytes);}
}

void AsciiSceneView::DrawTextFormat(const CameraVector *position,const char *format,...)
{
    assert(drawCount<8);AsciiDrawRecord &record=drawRecords[drawCount++];
    va_list arguments;va_start(arguments,format);vsprintf(record.text,format,arguments);va_end(arguments);
    record.position=*position;record.font=Options().font;record.value128=Options().value128;
    record.mode=mode;record.alignment=alignment;record.color=selectedIndex;
    record.scaleX=scaleX;record.scaleY=scaleY;
}
void DrawGroupedAsciiNumber(int value,const CameraVector *position)
{groupedValue=value;groupedPosition=*position;++groupedCount;}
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
void ResetController()
{
    memset(&rawAscii,0,sizeof(rawAscii));g_AsciiScene=reinterpret_cast<AsciiSceneView *>(rawAscii.bytes);
    memset(&rawMaster,0,sizeof(rawMaster));g_SecondaryMaster=reinterpret_cast<SecondaryMasterView *>(rawMaster.bytes);
    memset(&rawActor,0,sizeof(rawActor));
    memset(&rawController,0,sizeof(rawController));memset(&actorNode,0,sizeof(actorNode));
    drawCount=groupedValue=groupedCount=0;
    expectedActorId=0x55;expectedVmId=0x99;
    memset(&groupedPosition,0,sizeof(groupedPosition));
    g_AsciiScene->scaleX=g_AsciiScene->scaleY=1.0f;
    g_AsciiScene->selectedIndex=-1;g_AsciiScene->mode=0;g_AsciiScene->alignment=1;
    g_SecondaryMaster->first=0;g_RenderBatch=reinterpret_cast<RenderBatchView *>(renderer);
    memset(&vm,0,sizeof(vm));memset(&related,0,sizeof(related));
    vm.id=expectedVmId;vm.flags=0x20;rootNode.vm=&vm;rootNode.next=0;
    renderer->first=&rootNode;renderer->second=0;
    TestActor()->unknown27b4=expectedActorId;
    TestActor()->state.world.position.x=10.0;
    TestActor()->state.world.position.y=20.0;
    TestActor()->state.world.position.z=30.0;
    TestActor()->state.counter.value=7;
    TestActor()->state.counter.unknown004=10;
    actorNode.actor=reinterpret_cast<SecondaryActorDeleteView *>(TestActor());
    actorNode.next=0;g_SecondaryMaster->first=&actorNode;
    vm.flags=0x20;vm.scaleX=0.25f;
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
void TestControllerCallbacks()
{
    ResetController();
    SecondaryEndingControllerView *self=Controller();
    self->secondaryActorId=expectedActorId;self->time.current=20;
    self->firstCount=7;self->secondCount=3;self->factor=0.42f;
    assert(SessionOwner4534DrawCallback(self)==1);
    assert(drawCount==3);
    assert(!strcmp(drawRecords[0].text,"  7") && !strcmp(drawRecords[1].text,"  3"));
    assert(!strcmp(drawRecords[2].text," 41%"));
    assert(drawRecords[0].font==3 && drawRecords[1].font==3 && drawRecords[2].font==2);
    assert(drawRecords[0].position.x==512 && drawRecords[0].position.y==260);
    assert(drawRecords[1].position.x==512 && drawRecords[1].position.y==280);
    assert(drawRecords[2].position.x==512 && drawRecords[2].position.y==310);
    assert(Options().font==0);
    ++cases;

    ResetController();self=Controller();self->secondaryActorId=expectedActorId;self->time.current=19;
    assert(SessionOwner4534DrawCallback(self)==1 && drawCount==0);
    ++cases;

    ResetController();self=Controller();self->notificationDuration=5;
    self->notificationAmount=12345;self->notificationFactor=2.5f;
    self->notificationPosition.x=100;self->notificationPosition.y=200;self->notificationPosition.z=3;
    assert(SessionOwner4534AuxiliaryCallback(self)==1);
    assert(drawCount==1 && !strcmp(drawRecords[0].text,"*2.5"));
    assert(drawRecords[0].font==4 && drawRecords[0].value128==1);
    assert(drawRecords[0].color==static_cast<int>(0xff808080u));
    assert(drawRecords[0].mode==0 && drawRecords[0].alignment==0);
    assert(drawRecords[0].scaleX==2 && drawRecords[0].scaleY==2);
    assert(groupedCount==1 && groupedValue==12345);
    assert(groupedPosition.x==100 && groupedPosition.y==200 && groupedPosition.z==3);
    assert(g_AsciiScene->scaleX==1 && g_AsciiScene->scaleY==1 && g_AsciiScene->selectedIndex==-1);
    assert(Options().value128==0 && g_AsciiScene->mode==1 && g_AsciiScene->alignment==1);
    ++cases;

    ResetController();self=Controller();self->notificationDuration=4;
    self->notificationAmount=0;self->notificationFactor=1.5f;
    assert(SessionOwner4534AuxiliaryCallback(self)==1);
    assert(drawCount==1 && !strcmp(drawRecords[0].text,"*1.5"));
    assert(drawRecords[0].color==static_cast<int>(0xffffff00u) && drawRecords[0].font==4);
    assert(groupedCount==0 && Options().value128==0);
    assert(g_AsciiScene->mode==1 && g_AsciiScene->alignment==1);
    ++cases;

    ResetController();self=Controller();self->secondaryActorId=expectedActorId;
    self->time.current=60;self->countdownEndFrame=1860;self->notificationVmId=expectedVmId;
    assert(SessionOwner4534AuxiliaryCallback(self)==1);
    assert(drawCount==1 && !strcmp(drawRecords[0].text,"30:00"));
    assert(drawRecords[0].position.x==234 && drawRecords[0].position.y==36 && drawRecords[0].position.z==30);
    assert(drawRecords[0].color==static_cast<int>(0xc080ffc0u));
    assert(drawRecords[0].font==2 && drawRecords[0].value128==1);
    assert(drawRecords[0].mode==0 && drawRecords[0].alignment==1);
    assert(Options().value128==0 && g_AsciiScene->selectedIndex==-1 && g_AsciiScene->mode==0);
    assert(vm.flags==0x28 && vm.scaleX>0.699f && vm.scaleX<0.701f);
    assert(vm.offset.x==458 && vm.offset.y==52 && vm.offset.z==30);
    ++cases;

    ResetController();self=Controller();self->secondaryActorId=expectedActorId;
    self->time.current=60;self->countdownEndFrame=81;self->notificationVmId=expectedVmId;
    assert(SessionOwner4534AuxiliaryCallback(self)==1);
    assert(drawCount==1 && !strcmp(drawRecords[0].text," 0:34"));
    ++cases;

    ResetController();self=Controller();self->secondaryActorId=expectedActorId;self->time.current=59;
    assert(SessionOwner4534AuxiliaryCallback(self)==1);
    assert(!drawCount);
    ++cases;

    ResetController();self=Controller();self->secondaryActorId=expectedActorId;self->time.current=60;
    g_SecondaryMaster->first=0;
    assert(SessionOwner4534AuxiliaryCallback(self)==1);
    assert(!drawCount);
    ++cases;

    ResetController();self=Controller();self->secondaryActorId=expectedActorId;
    self->time.current=60;self->countdownEndFrame=1860;self->notificationVmId=expectedVmId;
    self->notificationDuration=4;self->notificationAmount=0;self->notificationFactor=1.5f;
    assert(SessionOwner4534AuxiliaryCallback(self)==1);
    assert(drawCount==2 && !strcmp(drawRecords[0].text,"*1.5") && !strcmp(drawRecords[1].text,"30:00"));
    assert(drawRecords[0].mode==0 && drawRecords[1].mode==1);
    assert(drawRecords[0].font==4 && drawRecords[1].font==2);
    assert(Options().value128==0 && g_AsciiScene->mode==1 && g_AsciiScene->alignment==1);
    assert(vm.flags==0x28 && vm.scaleX>0.699f && vm.scaleX<0.701f);
    assert(vm.offset.x==458 && vm.offset.y==52 && vm.offset.z==30);
    ++cases;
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
    TestControllerCallbacks();
    tracking=false;for(int i=0;i<allocationCount;++i)free(allocations[i]);free(renderer);
    printf("Session owner4534 protocols passed (%d cases)\n",cases);return 0;
}
