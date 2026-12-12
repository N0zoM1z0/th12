#include "SessionRetainedPoolLifetime.hpp"
#include "SecondaryItemUpdate.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#undef free
extern "C" void __cdecl free(void *);

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
float g_AnimationTimeScale;

namespace
{
ChainManagerView firstManager,secondManager;
SessionRetainedPoolStorageView *owner,*replacement;
SessionRetainedPoolRecordView *record;
ChainElement *oldUpdate,*lateDraw;
void *oldPrimary,*latePrimary,*ownReplacement;
int tracking,freeCount,enterCount,leaveCount,updateCalls;
bool rootFreed,chainChanged;
void Reset()
{
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(&firstManager,0,sizeof(firstManager));memset(&secondManager,0,sizeof(secondManager));
    g_ChainManager=&firstManager;g_SessionRetainedPool=0;
    tracking=freeCount=enterCount=leaveCount=0;rootFreed=chainChanged=false;
}
}
int __stdcall UpdateSecondaryItemPool(SecondaryItemPoolView *pool)
{
    assert(pool==reinterpret_cast<SecondaryItemPoolView *>(owner));
    ++updateCalls;
    return 7;
}
int __fastcall SessionRetainedPoolDrawCallback(void *) { assert(false);return 0; }
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION critical)
{
    assert(tracking==2 && critical==&g_MainRuntime.criticalSections[0]);++enterCount;
    assert(g_SessionRetainedPool==reinterpret_cast<SessionRetainedPoolPrefixView *>(owner));
    g_ChainManager=&secondManager;owner->drawChain=lateDraw;g_MainRuntime.flags=0;
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION) { ++leaveCount;assert(false); }
void __cdecl operator delete(void *pointer)
{
    if(tracking==2 && pointer==oldUpdate)
    {
        assert(!firstManager.updateHead.link.next && g_ChainManager==&secondManager);
        assert(g_SessionRetainedPool==reinterpret_cast<SessionRetainedPoolPrefixView *>(owner));
        chainChanged=true;
    }
    if(tracking==2 && pointer==owner)
    {
        assert(rootFreed==false && chainChanged && freeCount==5328);
        assert(!secondManager.drawHead.link.next && owner->count==7 && owner->cursor==19);
        for(int i=0;i<2664;++i)assert(!owner->records[i].primaryVm.generatedVertices && !owner->records[i].secondaryVm.generatedVertices);
        assert(g_SessionRetainedPool==reinterpret_cast<SessionRetainedPoolPrefixView *>(replacement));rootFreed=true;
    }
    free(pointer);
}
extern "C" void __cdecl FixtureFree(void *pointer)
{
    if(tracking==1)
    {
        assert(pointer==(freeCount ? latePrimary : record->secondaryVm.generatedVertices));
        if(!freeCount){record->primaryVm.generatedVertices=latePrimary;record->secondaryVm.generatedVertices=ownReplacement;}
        ++freeCount;
    }
    if(tracking==2)
    {
        int index=2663-freeCount/2;assert(index>=0);
        SceneAnimationVmView *vm=freeCount%2 ? &owner->records[index].primaryVm : &owner->records[index].secondaryVm;
        assert(vm->generatedVertices==pointer);
        if(!freeCount)
        {
            assert(!g_SessionRetainedPool && g_MainRuntime.criticalDepth[0]==1);
            g_SessionRetainedPool=reinterpret_cast<SessionRetainedPoolPrefixView *>(replacement);
            owner->records[2663].primaryVm.generatedVertices=latePrimary;
            vm->generatedVertices=ownReplacement;
        }
        else assert(g_SessionRetainedPool==reinterpret_cast<SessionRetainedPoolPrefixView *>(replacement));
        if(freeCount==1)assert(pointer==latePrimary);
        ++freeCount;
    }
    free(pointer);
}
int main()
{
    Reset();ReleaseSessionRetainedPool();
    void *memory=malloc(sizeof(SessionRetainedPoolRecordView));assert(memory);
    memset(memory,0xa5,sizeof(SessionRetainedPoolRecordView));record=new(memory) SessionRetainedPoolRecordView;
    assert(record->primaryVm.spriteId==-1 && record->secondaryVm.spriteId==-1);
    assert(!record->primaryVm.generatedVertices && !record->secondaryVm.generatedVertices);
    assert(record->unknown968[0]==0xa5 && record->unknown9b0[0x27]==0xa5);
    assert(*reinterpret_cast<unsigned int *>(static_cast<unsigned char *>(memory)+0x998)==0xa5a5a5a4u);
    assert(*reinterpret_cast<unsigned int *>(static_cast<unsigned char *>(memory)+0x9ac)==0xa5a5a5a4u);
    record->secondaryVm.generatedVertices=malloc(4);oldPrimary=record->primaryVm.generatedVertices=malloc(4);
    latePrimary=malloc(4);ownReplacement=malloc(4);tracking=1;record->~SessionRetainedPoolRecordView();
    assert(freeCount==2 && !record->primaryVm.generatedVertices && !record->secondaryVm.generatedVertices);
    tracking=0;free(oldPrimary);free(ownReplacement);free(memory);

    Reset();owner=CreateSessionRetainedPool();assert(owner && owner->stateFlags==2);
    assert(g_SessionRetainedPool==reinterpret_cast<SessionRetainedPoolPrefixView *>(owner));
    assert(owner->updateChain->priority==22 && owner->drawChain->priority==27);
    assert(owner->updateChain->context==owner && owner->drawChain->context==owner);
    ChainCallback update=owner->updateChain->callback;
    assert(update==SessionRetainedPoolUpdateCallback);
    assert(update(owner)==7 && updateCalls==1);
    SecondaryDialogueSessionView dialogue;
    memset(&dialogue,0,sizeof(dialogue));
    g_SecondaryDialogueSession=&dialogue;
    unsigned int &flags=*reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&dialogue)+0x60);
    for(int bit=0;bit<11;++bit)
    {
        flags=1u<<bit;
        bool paused=(flags&0x405)!=0;
        int previousCalls=updateCalls;
        assert(update(owner)==(paused ? 1 : 7));
        assert(updateCalls==previousCalls+!paused);
    }
    g_SecondaryDialogueSession=0;
    for(int i=0;i<2664;++i)assert(!owner->records[i].primaryVm.spriteId && !owner->records[i].secondaryVm.spriteId && !owner->records[i].firstTime.flags && !owner->records[i].secondTime.flags);
    oldUpdate=owner->updateChain;lateDraw=owner->drawChain;owner->drawChain=0;
    firstManager.drawHead.link.next=0;secondManager.drawHead.link.next=&lateDraw->link;
    lateDraw->link.previous=&secondManager.drawHead.link;
    replacement=new SessionRetainedPoolStorageView;g_SessionRetainedPool=reinterpret_cast<SessionRetainedPoolPrefixView *>(owner);
    for(int i=0;i<2664;++i)
    {
        owner->records[i].primaryVm.generatedVertices=malloc(4);owner->records[i].secondaryVm.generatedVertices=malloc(4);
        assert(owner->records[i].primaryVm.generatedVertices && owner->records[i].secondaryVm.generatedVertices);
    }
    oldPrimary=owner->records[2663].primaryVm.generatedVertices;latePrimary=malloc(4);ownReplacement=malloc(4);
    owner->count=7;owner->cursor=19;g_MainRuntime.flags=0x8000;tracking=2;ReleaseSessionRetainedPool();
    assert(rootFreed && freeCount==5328 && enterCount==1 && !leaveCount && g_MainRuntime.criticalDepth[0]==1);
    tracking=0;free(oldPrimary);free(ownReplacement);delete replacement;assert(!g_SessionRetainedPool);
    ReleaseSessionRetainedPool();return 0;
}
