#include "SessionLowerCleanup.hpp"
#include "ActorPopupIndependentLifetime.hpp"
#include <new>
#include "SessionHostLifetime.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#undef free
extern "C" void __cdecl free(void *);
MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
void *g_SessionOwner44f4,*g_SessionOwner4524,*g_SessionOwner4534;
void *g_SessionOwner43d4,*g_SessionOwner43c4,*g_SessionOwner43e4;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
float g_AnimationTimeScale;
// The existing 88h settings declaration is only a prefix. Back it by the
// actual 98h physical projection, through a link alias, before using 90h/94h.
extern "C" { SessionSettingValueFieldsView FixtureSettingsStorage; }

namespace
{
ChainManagerView manager,lateManager;
int mode,enters,leaves,notified,releasedNodes,freeStage;
int popupDeletes;
bool observePopupDelete;
ChainElement *firstChain,*lateDraw;
SessionListOwner44f4PrefixView *listOwner;
SessionFileOwner43d4PrefixView *fileOwner;
SessionVmOwner4524PrefixView *vmOwner;
SessionVmOwner43c4View *fullOwner;
VmBindingBlockView *capturedBlock;
void *firstBuffer,*replacementBuffer,*oldData,*lateData;
void *block010,*block014,*block00c,*blockIds;
RenderBatchView *firstRenderer,*otherRenderer;
AnimationBindingVmView bound[5];
AnimationBindingNodeView nodes[5];
SessionOwnedNodeView left,tail,otherLeft;

struct TestNode
{
    virtual void Slot0(){assert(false);}
    virtual void Slot1(){assert(false);}
    virtual void Slot2(){assert(false);}
    virtual void Slot3(){assert(false);}
    virtual void Release()
    {
        ++releasedNodes;
        if(releasedNodes==1)
        {
            // The owner must use the saved successor for traversal, but fresh
            // links for unlinking after this virtual callback.
            previous=&left;next=&tail;
        }
        else { assert(releasedNodes==2);previous=&otherLeft;next=0; }
    }
    SessionOwnedNodeView *previous,*next;
};

ChainElement *Attach(ChainNode &head)
{
    ChainElement *element=new ChainElement;memset(element,0,sizeof(*element));
    element->flags=1;element->link.element=element;
    element->link.previous=&head;element->link.next=head.next;
    if(head.next)head.next->previous=&element->link;
    head.next=&element->link;return element;
}
void Reset(int which)
{
    mode=which;enters=leaves=notified=releasedNodes=freeStage=0;
    popupDeletes=0;observePopupDelete=false;
    firstChain=lateDraw=0;listOwner=0;fileOwner=0;vmOwner=0;fullOwner=0;capturedBlock=0;
    firstBuffer=replacementBuffer=oldData=lateData=0;
    block010=block014=block00c=blockIds=0;
    g_SessionOwner44f4=g_SessionOwner4524=g_SessionOwner4534=0;
    g_SessionOwner43d4=g_SessionOwner43c4=0;
    g_SessionOwner43e4=reinterpret_cast<void *>(0x1234);
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(&manager,0,sizeof(manager));memset(&lateManager,0,sizeof(lateManager));g_ChainManager=&manager;
    g_RenderBatch=firstRenderer;
    memset(firstRenderer,0,0x88ed54);memset(otherRenderer,0,0x88ed54);
    memset(bound,0,sizeof(bound));memset(nodes,0,sizeof(nodes));
    for(int i=0;i<5;++i)
    {
        bound[i].id=i+1;nodes[i].vm=&bound[i];nodes[i].next=i==4 ? 0 : &nodes[i+1];
    }
    reinterpret_cast<AnimationBindingListsView *>(firstRenderer)->first=nodes;
    memset(&FixtureSettingsStorage,0,sizeof(FixtureSettingsStorage));
    FixtureSettingsStorage.limit=100;FixtureSettingsStorage.step=10;
    assert(reinterpret_cast<void *>(&g_SessionSettings)==&FixtureSettingsStorage);
}
}
void __cdecl operator delete(void *pointer)
{
    if(pointer && pointer==firstChain)
    {
        if(mode==1)
        {
            g_ChainManager=&lateManager;listOwner->drawChain=lateDraw;
            // Post-call flags are fresh: skip this Leave and both guards
            // on the next removal, which captures the replacement manager.
            g_MainRuntime.flags=0;
        }
        if(mode==3)
        {
            assert(bound[0].flags==0x10000000 && !bound[1].flags);
            g_RenderBatch=otherRenderer;
            fileOwner->file=reinterpret_cast<AnimationFileView *>(2);
        }
    }
    if(pointer && pointer==capturedBlock)
    {
        assert(mode==5 && freeStage==4 && !g_SessionOwner43c4);
        assert(fullOwner->bindings==capturedBlock);
        fullOwner->bindings=reinterpret_cast<VmBindingBlockView *>(3);
        fullOwner->data=lateData;fullOwner->vm.generatedVertices=firstBuffer;
        g_SessionOwner43c4=reinterpret_cast<void *>(4);
        ++freeStage;
    }
    if(observePopupDelete && pointer==vmOwner)
    {
        assert(mode==2 && freeStage==1 && g_SessionOwner4524==reinterpret_cast<void *>(5));
        assert(!vmOwner->vm.generatedVertices);
        ++popupDeletes;
    }
    free(pointer);
}
extern "C" void __cdecl FixtureFree(void *pointer)
{
    if(mode==2 && pointer==firstBuffer)
    {
        assert(!g_SessionOwner4524 && vmOwner->vm.generatedVertices==pointer);
        vmOwner->vm.generatedVertices=replacementBuffer;
        g_SessionOwner4524=reinterpret_cast<void *>(5);++freeStage;
    }
    if(mode==5 && pointer)
    {
        if(pointer==block010){assert(freeStage==0);++freeStage;}
        else if(pointer==block014){assert(freeStage==1);++freeStage;}
        else if(pointer==blockIds){assert(freeStage==2 && bound[4].flags==0x10000000);++freeStage;}
        else if(pointer==block00c){assert(freeStage==3);++freeStage;}
        else if(pointer==lateData)
        {
            assert(freeStage==5 && !fullOwner->bindings && fullOwner->data==pointer);
            fullOwner->data=oldData;++freeStage;
        }
        else if(pointer==firstBuffer)
        {
            assert(freeStage==6 && !fullOwner->data);
            fullOwner->vm.generatedVertices=replacementBuffer;++freeStage;
        }
        else assert(false);
    }
    free(pointer);
}
// The original event switch is not reconstructed. This explicit fixture
// observes the clamp and changes state to exercise native post-call reloads.
void __stdcall DispatchSessionHostEvent(SessionHostStorageView *host,int code,int value)
{
    assert(host==reinterpret_cast<SessionHostStorageView *>(0x1234) && code==2 && !value);
    assert(FixtureSettingsStorage.current==100);++notified;
    FixtureSettingsStorage.current=37;FixtureSettingsStorage.step=100;
    if(mode==5)
    {
        assert(fullOwner->animationIds[0]==0 && bound[0].flags==0x10000000);
        fullOwner->animationIds[0]=4;
    }
}
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION critical)
{
    assert(critical==&g_MainRuntime.criticalSections[0]);++enters;
    if(mode==1)g_ChainManager=&lateManager;
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION critical)
{assert(critical==&g_MainRuntime.criticalSections[0]);++leaves;}

int main()
{
    firstRenderer=static_cast<RenderBatchView *>(calloc(1,0x88ed54));
    otherRenderer=static_cast<RenderBatchView *>(calloc(1,0x88ed54));assert(firstRenderer && otherRenderer);
    Reset(1);
    SessionListOwner44f4PrefixView list;memset(&list,0,sizeof(list));listOwner=&list;
    TestNode *a=new TestNode,*b=new TestNode;
    SessionOwnedNodeView *av=reinterpret_cast<SessionOwnedNodeView *>(a),*bv=reinterpret_cast<SessionOwnedNodeView *>(b);
    assert(reinterpret_cast<char *>(&a->previous)-reinterpret_cast<char *>(a)==4);
    a->previous=&otherLeft;a->next=bv;b->previous=av;b->next=0;list.first=av;
    firstChain=list.updateChain=Attach(manager.updateHead.link);
    ChainElement *oldDraw=list.drawChain=Attach(manager.drawHead.link);
    lateDraw=Attach(lateManager.drawHead.link);g_MainRuntime.flags=0x8000;
    g_SessionOwner44f4=&list;DestroySessionOwner44f4(&list);
    assert(releasedNodes==2 && !g_SessionOwner44f4 && list.first==av);
    assert(left.next==&tail && tail.previous==&left && !otherLeft.next);
    assert(!manager.updateHead.link.next && manager.drawHead.link.next==&oldDraw->link);
    assert(!lateManager.drawHead.link.next && enters==1 && !leaves && g_MainRuntime.criticalDepth[0]==1);
    firstChain=0;UnregisterChainElement(&manager,oldDraw);

    Reset(2);
    // Physical prefix fixtures: their default member construction is not a
    // reconstruction or invocation of the original parent constructors.
    vmOwner=new SessionVmOwner4524PrefixView;memset(vmOwner,0,sizeof(*vmOwner));
    firstBuffer=vmOwner->vm.generatedVertices=malloc(4);replacementBuffer=malloc(4);
    g_SessionOwner4524=vmOwner;vmOwner->~SessionVmOwner4524PrefixView();
    assert(freeStage==1 && !vmOwner->vm.generatedVertices && g_SessionOwner4524==reinterpret_cast<void *>(5));
    operator delete(vmOwner);free(replacementBuffer);

    // The standalone popup slot constructor changes only timer flag bit 0.
    const unsigned int timerWords[]={0,1,2,3,0xffffffffu,0x80000001u};
    for(unsigned int i=0;i<sizeof(timerWords)/sizeof(*timerWords);++i)
    {
        union { double alignment; unsigned char bytes[sizeof(ActorInstructionPopup)+8]; } guarded;
        memset(guarded.bytes,0xa5,sizeof(guarded.bytes));
        ActorInstructionPopup *slot=reinterpret_cast<ActorInstructionPopup *>(guarded.bytes+4);
        slot->time.flags=timerWords[i];
        unsigned char expected[sizeof(guarded.bytes)];
        memcpy(expected,guarded.bytes,sizeof(expected));
        const unsigned int flags=timerWords[i]&~1u;
        memcpy(expected+4+offsetof(ActorInstructionPopup,time)+offsetof(SceneVmTimer,flags),&flags,4);
        assert(new(slot) ActorInstructionPopup==slot);
        assert(!memcmp(guarded.bytes,expected,sizeof(expected)));
    }
    Reset(0);
    union { double alignment; unsigned char bytes[sizeof(SessionVmOwner4524PrefixView)+8]; } guarded;
    memset(guarded.bytes,0xa5,sizeof(guarded.bytes));
    SessionVmOwner4524PrefixView *popupStorage=reinterpret_cast<SessionVmOwner4524PrefixView *>(guarded.bytes+4);
    assert(ConstructActorPopupStorage(popupStorage)==popupStorage && g_SessionOwner4524==popupStorage);
    const unsigned char *body=reinterpret_cast<const unsigned char *>(popupStorage);
    assert(popupStorage->stateFlags==2);
    for(size_t i=4;i<sizeof(*popupStorage);++i)assert(!body[i]);
    popupStorage->~SessionVmOwner4524PrefixView();
    assert(!g_SessionOwner4524);
    for(int i=0;i<4;++i)assert(guarded.bytes[i]==0xa5 && guarded.bytes[sizeof(guarded.bytes)-1-i]==0xa5);

    // Invoke the independent deleting owner through the actual destructor,
    // including both registered chains and the member free observation.
    for(int locking=0;locking<2;++locking)
    {
        Reset(2);
        vmOwner=ConstructActorPopupStorage(static_cast<SessionVmOwner4524PrefixView *>(operator new(sizeof(*vmOwner))));
        vmOwner->updateChain=Attach(manager.updateHead.link);
        vmOwner->drawChain=Attach(manager.drawHead.link);
        g_MainRuntime.flags=locking?0x8000:0;
        firstBuffer=vmOwner->vm.generatedVertices=malloc(4);
        replacementBuffer=malloc(4);
        observePopupDelete=true;
        const size_t address=reinterpret_cast<size_t>(vmOwner);
        assert(reinterpret_cast<size_t>(DeleteActorPopupStorage(vmOwner))==address);
        observePopupDelete=false;
        assert(popupDeletes==1 && freeStage==1 && g_SessionOwner4524==reinterpret_cast<void *>(5));
        assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
        assert(enters==2*locking && leaves==2*locking && !g_MainRuntime.criticalDepth[0]);
        free(replacementBuffer);
    }

    Reset(3);
    SessionFileOwner43d4PrefixView file;memset(&file,0,sizeof(file));fileOwner=&file;
    *reinterpret_cast<AnimationFileView **>(reinterpret_cast<char *>(&bound[0])+0x3f8)=reinterpret_cast<AnimationFileView *>(1);
    *reinterpret_cast<AnimationFileView **>(reinterpret_cast<char *>(&bound[1])+0x3f8)=reinterpret_cast<AnimationFileView *>(2);
    file.file=reinterpret_cast<AnimationFileView *>(1);firstChain=file.updateChain=Attach(manager.updateHead.link);
    file.drawChain=Attach(manager.drawHead.link);g_SessionOwner43d4=&file;
    DestroySessionOwner43d4(&file);
    assert(!g_SessionOwner43d4 && bound[0].flags==0x10000000 && !bound[1].flags);
    assert(g_RenderBatch==otherRenderer && !manager.updateHead.link.next && !manager.drawHead.link.next);

    Reset(4);
    SessionThreeChainOwner4534PrefixView three;memset(&three,0,sizeof(three));
    three.updateChain=Attach(manager.updateHead.link);three.drawChain=Attach(manager.drawHead.link);
    three.auxiliaryChain=Attach(manager.updateHead.link);three.animationId=2;g_SessionOwner4534=&three;
    g_MainRuntime.flags=0x8000;DestroySessionOwner4534(&three);
    assert(!g_SessionOwner4534 && !three.animationId && bound[1].flags==0x10000000);
    assert(enters==3 && leaves==3 && !g_MainRuntime.criticalDepth[0]);
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);

    Reset(0);
    FixtureSettingsStorage.current=100;assert(!AdjustSessionSettingValue(&g_SessionSettings,-20));
    assert(FixtureSettingsStorage.current==100 && !notified);
    FixtureSettingsStorage.current=8;assert(!AdjustSessionSettingValue(&g_SessionSettings,1));
    assert(AdjustSessionSettingValue(&g_SessionSettings,1) && FixtureSettingsStorage.current==10);
    FixtureSettingsStorage.current=95;assert(AdjustSessionSettingValue(&g_SessionSettings,5));
    assert(FixtureSettingsStorage.current==100 && !notified); // Equality does not notify.
    FixtureSettingsStorage.current=95;assert(!AdjustSessionSettingValue(&g_SessionSettings,20));
    // Both values must be reloaded: caching either old100/current or old10/step
    // changes this false result to true.
    assert(notified==1 && FixtureSettingsStorage.current==37 && FixtureSettingsStorage.step==100);

    Reset(5);
    fullOwner=new SessionVmOwner43c4View;memset(fullOwner,0,sizeof(*fullOwner));
    fullOwner->selectionGate=1;g_SessionHostPrimarySelection=2;g_SessionHostSecondarySelection=1;
    fullOwner->animationIds[0]=1;fullOwner->animationIds[1]=2;fullOwner->animationIds[2]=3;
    FixtureSettingsStorage.current=95;fullOwner->updateChain=Attach(manager.updateHead.link);
    fullOwner->drawChain=Attach(manager.drawHead.link);fullOwner->auxiliaryChain=Attach(manager.updateHead.link);
    capturedBlock=fullOwner->bindings=new VmBindingBlockView;memset(capturedBlock,0,sizeof(*capturedBlock));
    capturedBlock->count=2;capturedBlock->ids=static_cast<unsigned int *>(malloc(8));
    capturedBlock->ids[0]=5;capturedBlock->ids[1]=0;blockIds=capturedBlock->ids;
    block010=capturedBlock->storage010=malloc(4);block014=capturedBlock->storage014=malloc(4);
    block00c=capturedBlock->storage00c=malloc(4);
    oldData=fullOwner->data=malloc(4);lateData=malloc(4);firstBuffer=malloc(4);replacementBuffer=malloc(4);
    g_SessionOwner43c4=fullOwner;fullOwner->~SessionVmOwner43c4View();
    assert(notified==1 && freeStage==7 && g_SessionOwner43c4==reinterpret_cast<void *>(4));
    for(int i=0;i<5;++i)assert(bound[i].flags==0x10000000);
    assert(!fullOwner->bindings && !fullOwner->data && !fullOwner->vm.generatedVertices);
    for(int j=0;j<3;++j)assert(!fullOwner->animationIds[j]);
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
    operator delete(fullOwner);free(oldData);free(replacementBuffer);
    free(firstRenderer);free(otherRenderer);
    return 0;
}
