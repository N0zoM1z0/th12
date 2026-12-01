#include "SessionActorFilesLifetime.hpp"
#include "MainRuntime.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#undef free
extern "C" void __cdecl free(void *);

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
RenderBatchView *g_RenderBatch;
SecondaryHostFilesView *g_SecondaryActorFiles;
float g_AnimationTimeScale;
ErrorLogBufferView g_RuntimeLog;
extern const char g_SessionActorAnimationFilename[]="fixture actor.anm";
extern const char g_SessionActorAnimationError[]="fixture acquisition failed";

namespace
{
ChainManagerView firstManager,secondManager;
RenderBatchView *firstRenderer,*secondRenderer;
AnimationDocumentView file,lateFile;
SceneAnimationVmView marked,unrelated;
SceneVmNodeView node,otherNode;
SessionActorFilesStorageView *owner,*replacement;
ChainElement *oldUpdate,*lateDraw;
void *oldBuffer,*lateBuffer,*ownReplacement;
void *recordPointer;
int acquireMode,logCount,enterCount,leaveCount,tracking,freeCount;
bool rootFreed,chainChanged;
void Setup()
{
    memset(&firstManager,0,sizeof(firstManager));memset(&secondManager,0,sizeof(secondManager));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(firstRenderer,0,0x88ed54);memset(secondRenderer,0,0x88ed54);
    g_ChainManager=&firstManager;g_RenderBatch=firstRenderer;g_SecondaryActorFiles=0;
    logCount=enterCount=leaveCount=tracking=freeCount=0;rootFreed=chainChanged=false;
    marked.file=&lateFile;marked.flags.value=0;unrelated.file=&file;unrelated.flags.value=0;
    node.vm=&marked;node.next=&otherNode;otherNode.vm=&unrelated;otherNode.next=0;
    reinterpret_cast<SceneVmRegistryView *>(secondRenderer)->first=&node;
}
}
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int index,const char *filename)
{
    assert(index==6 && filename==g_SessionActorAnimationFilename && g_SecondaryActorFiles);
    return acquireMode ? &file : 0;
}
const char *__cdecl AppendLog(LogBufferView *log,const char *format,...)
{ ++logCount;assert(log==&g_RuntimeLog.buffer && format==g_SessionActorAnimationError);return format; }
int __fastcall SessionActorFilesUpdateCallback(void *) { assert(false);return 0; }
int __fastcall SessionActorFilesDrawCallback(void *) { assert(false);return 0; }
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION critical)
{
    ++enterCount;
    assert(tracking==2 && critical==&g_MainRuntime.criticalSections[0]);
    assert(g_SecondaryActorFiles==reinterpret_cast<SecondaryHostFilesView *>(owner));
    // First removal must keep its earlier manager capture. Later removal and
    // file marking must read the replacement manager, chain, renderer and file.
    g_ChainManager=&secondManager;owner->drawChain=lateDraw;
    g_RenderBatch=secondRenderer;owner->file=reinterpret_cast<AnimationFileView *>(&lateFile);
    g_MainRuntime.flags=0;
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION) { ++leaveCount;assert(false); }
void __cdecl operator delete(void *pointer)
{
    if (tracking==2 && pointer==oldUpdate)
    {
        chainChanged=true;
        assert(!firstManager.updateHead.link.next && g_ChainManager==&secondManager);
        assert(g_SecondaryActorFiles==reinterpret_cast<SecondaryHostFilesView *>(owner));
    }
    if (tracking==2 && pointer==owner)
    {
        assert(chainChanged && freeCount==2001 && !secondManager.drawHead.link.next);
        assert(g_SecondaryActorFiles==reinterpret_cast<SecondaryHostFilesView *>(replacement));
        for(int i=0;i<2001;++i)assert(!owner->records[i].vm.generatedVertices);
        rootFreed=true;
    }
    free(pointer);
}
extern "C" void __cdecl FixtureFree(void *pointer)
{
    if (tracking==1)
    {
        assert(pointer==recordPointer);
        reinterpret_cast<SessionActorFileRecordView *>(owner)->vm.generatedVertices=ownReplacement;
        ++freeCount;
    }
    if (tracking==2)
    {
        int index=2000-freeCount;
        assert(index>=0 && pointer==owner->records[index].vm.generatedVertices);
        if (!freeCount)
        {
            assert(!g_SecondaryActorFiles && marked.flags.value==0x10000000 && !unrelated.flags.value);
            assert(g_MainRuntime.criticalDepth[0]==1);
            g_SecondaryActorFiles=reinterpret_cast<SecondaryHostFilesView *>(replacement);
            owner->records[1999].vm.generatedVertices=lateBuffer;
            owner->records[2000].vm.generatedVertices=ownReplacement;
        }
        else assert(g_SecondaryActorFiles==reinterpret_cast<SecondaryHostFilesView *>(replacement));
        if(index==1999)assert(pointer==lateBuffer);
        ++freeCount;
    }
    free(pointer);
}
int main()
{
    firstRenderer=static_cast<RenderBatchView *>(calloc(1,0x88ed54));
    secondRenderer=static_cast<RenderBatchView *>(calloc(1,0x88ed54));assert(firstRenderer && secondRenderer);
    Setup();
    void *memory=malloc(sizeof(SessionActorFileRecordView));assert(memory);memset(memory,0xa5,sizeof(SessionActorFileRecordView));
    SessionActorFileRecordView *record=new(memory) SessionActorFileRecordView;
    assert(record->vm.spriteId==-1 && !record->vm.generatedVertices);
    assert(record->unknown000[0]==0xa5 && record->unknown9ec[11]==0xa5);
    assert(record->firstTime.flags==0xa5a5a5a4u && record->secondTime.flags==0xa5a5a5a4u);
    for(int i=0;i<13;++i)
    {
        assert(record->timers[i].time.flags==0xa5a5a5a4u);
        assert(*reinterpret_cast<unsigned int *>(static_cast<unsigned char *>(memory)+0x710+i*0x34)==0xa5a5a5a4u);
        assert(*reinterpret_cast<unsigned int *>(static_cast<unsigned char *>(memory)+0x728+i*0x34)==0xa5a5a5a5u);
    }
    assert(record->lastTime.flags==0xa5a5a5a4u);
    recordPointer=record->vm.generatedVertices=malloc(4);ownReplacement=malloc(4);
    owner=reinterpret_cast<SessionActorFilesStorageView *>(record);tracking=1;
    record->~SessionActorFileRecordView();
    assert(freeCount==1 && !record->vm.generatedVertices);tracking=0;free(ownReplacement);free(memory);

    Setup();acquireMode=0;assert(!CreateSessionActorFiles() && !g_SecondaryActorFiles && logCount==1);
    acquireMode=1;owner=CreateSessionActorFiles();assert(owner);
    assert(owner->nextRecord==owner->records && owner->records[2000].state532==5 && !owner->stateFlags);
    assert(owner->updateChain->priority==21 && owner->drawChain->priority==31);
    for(int i=0;i<2001;++i)assert(!owner->records[i].vm.spriteId && !owner->records[i].lastTime.flags);
    owner->unknown014[0]=0x5a;oldBuffer=owner->records[0].vm.generatedVertices=malloc(4);
    ResetSessionActorFiles();
    assert(!owner->records[0].vm.generatedVertices && owner->records[2000].state532==5);
    assert(owner->unknown014[0]==0x5a && owner->file==reinterpret_cast<AnimationFileView *>(&file));
    free(oldBuffer); // Native reset is a raw clear; it does not free this storage.

    // Put the original draw node in the later manager; the critical-section
    // hook supplies it only after the first chain field was consumed.
    lateDraw=owner->drawChain;oldUpdate=owner->updateChain;owner->drawChain=0;
    firstManager.drawHead.link.next=0;
    secondManager.drawHead.link.next=&lateDraw->link;lateDraw->link.previous=&secondManager.drawHead.link;
    replacement=new SessionActorFilesStorageView;
    g_SecondaryActorFiles=reinterpret_cast<SecondaryHostFilesView *>(owner);
    for(int i=0;i<2001;++i){owner->records[i].vm.generatedVertices=malloc(4);assert(owner->records[i].vm.generatedVertices);}
    oldBuffer=owner->records[1999].vm.generatedVertices;lateBuffer=malloc(4);ownReplacement=malloc(4);
    g_MainRuntime.flags=0x8000;tracking=2;ReleaseSessionActorFiles();
    assert(rootFreed && enterCount==1 && !leaveCount && g_MainRuntime.criticalDepth[0]==1);
    tracking=0;free(oldBuffer);free(ownReplacement);delete replacement;
    assert(!g_SecondaryActorFiles);ReleaseSessionActorFiles();
    free(firstRenderer);free(secondRenderer);return 0;
}
