#include "SessionOwner43c4Initialization.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
void *g_SessionOwner44f4,*g_SessionOwner4524,*g_SessionOwner4534;
void *g_SessionOwner43d4,*g_SessionOwner43c4,*g_SessionOwner43e4;
SessionSettingsPrefixView g_SessionSettings;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
float g_AnimationTimeScale=1.0f;

namespace
{
ChainManagerView manager;
SessionVmOwner43c4View *allocation;
unsigned char *storage;
void *chains[2];
int attempts,failAt,deletions,chainDeletions,releases;
bool tracking;

void CheckRedzones()
{
    for (int i=0;i<16;++i)
        assert(storage[i]==0xa5 && storage[16+0x524+i]==0xa5);
}
void CheckClearedOwner()
{
    assert(g_SessionOwner43c4==allocation && allocation->stateFlags==2);
    const unsigned char *bytes=reinterpret_cast<unsigned char *>(allocation);
    for (unsigned int i=4;i<sizeof(*allocation);++i) assert(bytes[i]==0);
    assert(allocation->vm.spriteId==0 && !allocation->firstTime.flags &&
        !allocation->secondTime.flags);
    CheckRedzones();
}
void CheckChain(ChainElement *element,int index)
{
    assert(element==chains[index] && element->context==allocation);
    assert(element->flags==0xa6a6a6a7u && element->priority==(index ? 35 : 17));
    assert(!element->unknown0c && !element->auxiliaryCallback);
    assert(element->link.element==element && !element->link.next);
    assert(element->link.previous==(index ? &manager.drawHead.link : &manager.updateHead.link));
    assert(element->callback==(index ? SessionOwner43c4DrawCallback : SessionOwner43c4UpdateCallback));
}
void Example(int failure)
{
    memset(&manager,0,sizeof(manager));g_ChainManager=&manager;
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    allocation=0;storage=0;chains[0]=chains[1]=0;
    attempts=deletions=chainDeletions=releases=0;failAt=failure;
    g_SessionOwner43c4=reinterpret_cast<void *>(0x1234);
    tracking=true;
    bool caught=false;
    try
    {
        SessionVmOwner43c4View *result=CreateSessionOwner43c4();
        assert(!failure && result==allocation && attempts==3);
        CheckChain(result->updateChain,0);CheckChain(result->drawChain,1);
        assert(manager.updateHead.link.next==&result->updateChain->link);
        assert(manager.drawHead.link.next==&result->drawChain->link);
        assert(result->updateChain->callback(result)==73);
        assert(result->drawChain->callback(result)==1);
    }
    catch (const std::bad_alloc &)
    {
        caught=true;assert(failure && attempts==failure && !deletions && !chainDeletions);
        if (failure==1) assert(!allocation && g_SessionOwner43c4==reinterpret_cast<void *>(0x1234));
        else
        {
            // The native factory does not add RAII cleanup around Initialize.
            assert(g_SessionOwner43c4==allocation && !allocation->drawChain);
            if (failure==2) assert(!allocation->updateChain);
            else CheckChain(allocation->updateChain,0);
        }
    }
    assert(caught==(failure!=0));
    if (allocation)
    {
        delete allocation;
        assert(!g_SessionOwner43c4 && deletions==1 && releases==3);
        assert(chainDeletions==(failure==2 ? 0 : failure==3 ? 1 : 2));
        assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
        CheckRedzones();free(storage);
    }
    tracking=false;
}
}

void *__cdecl operator new(size_t bytes)
{
    if (!tracking) { void *p=malloc(bytes);if (!p) throw std::bad_alloc();return p; }
    ++attempts;
    if (attempts==failAt) throw std::bad_alloc();
    if (attempts==1)
    {
        assert(bytes==0x524);
        storage=static_cast<unsigned char *>(malloc(bytes+32));assert(storage);
        memset(storage,0xa5,bytes+32);
        allocation=reinterpret_cast<SessionVmOwner43c4View *>(storage+16);
        return allocation;
    }
    assert(bytes==0x24 && attempts<=3);
    if (attempts==2) CheckClearedOwner();
    else { CheckChain(allocation->updateChain,0);assert(!allocation->drawChain); }
    void *p=malloc(bytes);assert(p);memset(p,0xa6,bytes);chains[attempts-2]=p;return p;
}
void __cdecl operator delete(void *pointer)
{
    if (tracking && pointer && pointer==allocation)
    {
        assert(!g_SessionOwner43c4 && !allocation->vm.generatedVertices);
        ++deletions;CheckRedzones();return;
    }
    if (tracking && pointer && (pointer==chains[0] || pointer==chains[1]))
    {
        ChainElement *element=static_cast<ChainElement *>(pointer);
        assert(!element->callback && !element->link.previous && !element->link.next);
        ++chainDeletions;
    }
    free(pointer);
}
int __fastcall SessionOwner43c4UpdateCallback(void *context)
{assert(context==allocation);return 73;}
int __fastcall SessionOwner43c4DrawCallback(void *context)
{assert(context==allocation);return 1;}
void __stdcall ReleaseSecondaryAnimation(AnimationVmId id)
{assert(!id.value);++releases;}
int __stdcall AdjustSessionSettingValue(SessionSettingsPrefixView *,int)
{assert(false);return 0;}
void __stdcall MarkMenuFileAnimations(RenderBatchView *,AnimationFileView *)
{assert(false);}
VmBindingBlockView::~VmBindingBlockView() { assert(false); }

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Example(0);Example(1);Example(2);Example(3);
    puts("Session owner43c4 actual creation/registration/cleanup examples passed");
    return 0;
}
