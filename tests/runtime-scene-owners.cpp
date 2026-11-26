#include "RuntimeSceneOwners.hpp"
#include "GameplaySceneLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationDocument.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#undef free
extern "C" void __cdecl free(void *);

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
EndingSceneView *g_EndingScene;
void *g_EndingAuxiliary;
unsigned int g_RuntimeSceneLoading;
struct SecondaryDialogueSessionView { int value; };
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
TitleSceneView *g_TitleScene;
GameplaySceneView *g_GameplayScene;
ReplaySessionView *g_ReplaySession;
AsciiSceneView *g_AsciiScene;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;

namespace
{
SceneVmRegistryView *first, *second;
SceneAnimationVmView vm[8];
ChainManagerView chainA, chainB, decoyChain;
ChainElement *updateElement, *drawElement;
EndingSceneView *parent, *otherScene;
EndingSceneAnimationsView *animations, *spareAnimations;
AnimationDocumentView *documents[4], *replacementDocument, *spareDocument;
void *script, *secondData;
struct Texture { void **vtable; } texture;
void *textureMethods[22];
int mode, waits, closes;
char events[128]; int eventCount;
void Event(char value) { assert(eventCount<127); events[eventCount++]=value; events[eventCount]=0; }
void ResetEvents(int selected) { mode=selected; waits=closes=eventCount=0; events[0]=0; }
AnimationDocumentSlotsView *Slots(SceneVmRegistryView *renderer)
{ return reinterpret_cast<AnimationDocumentSlotsView *>(renderer); }
EndingSceneView *NewScene()
{
    EndingSceneView *value=new EndingSceneView; memset(value,0,sizeof(*value)); return value;
}
EndingSceneAnimationsView *NewAnimations()
{
    EndingSceneAnimationsView *value=new EndingSceneAnimationsView;
    memset(value->ids,0,sizeof(value->ids)); value->worker.entry=0; return value;
}
void ClearRenderers()
{
    memset(first,0,sizeof(*first)); memset(second,0,sizeof(*second));
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(first);
}
int __fastcall Callback(void *) { return 1; }
ChainElement *Link(ChainManagerView &manager)
{
    ChainElement *value=new ChainElement; memset(value,0,sizeof(*value));
    value->flags=1; value->callback=Callback; value->link.element=value;
    value->link.previous=&manager.updateHead.link;
    manager.updateHead.link.next=&value->link; return value;
}
ULONG __stdcall TextureRelease(IDirect3DTexture9 *self)
{
    assert(mode==2 && self==reinterpret_cast<IDirect3DTexture9 *>(&texture)); Event('T');
    assert(vm[7].flags.value&0x10000000u);
    Slots(second)->files[28]=replacementDocument;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(first); return 0;
}
void WorkerConstruction()
{
    union { double align; unsigned char bytes[sizeof(RuntimeWorkerView)+8]; } storage;
    memset(storage.bytes,0xa5,sizeof(storage.bytes));
    RuntimeWorkerView *worker=new (storage.bytes+4) RuntimeWorkerView;
    assert(!worker->thread && !worker->threadId && !worker->stopRequested && !worker->active);
    assert(worker->unknown014==0xa5a5a5a5 && reinterpret_cast<unsigned int>(worker->entry)==0xa5a5a5a5);
    assert(*reinterpret_cast<void ***>(worker)); worker->~RuntimeWorkerView();
    for (int i=0;i<4;++i) assert(storage.bytes[i]==0xa5 && storage.bytes[sizeof(storage.bytes)-1-i]==0xa5);
    assert(reinterpret_cast<unsigned int>(worker->entry)==0xa5a5a5a5);
}
void AnimationCleanup()
{
    ClearRenderers(); ResetEvents(1);
    for (int i=0;i<8;++i)
    {
        vm[i].id=i; vm[i].flags.value=0; vm[i].parent=0;
        vm[i].updateNode.Reset(&vm[i]); vm[i].drawNode.Reset(&vm[i]);
    }
    vm[0].id=0; vm[1].id=10; vm[2].id=30; vm[3].id=10; vm[4].id=20;
    second->first=&vm[0].updateNode; vm[0].updateNode.next=&vm[1].updateNode;
    vm[1].updateNode.next=&vm[2].updateNode;
    second->second=&vm[3].updateNode; vm[3].updateNode.next=&vm[4].updateNode;
    vm[1].drawNode.next=&vm[5].drawNode; vm[5].parent=&vm[1];
    vm[2].drawNode.next=&vm[6].drawNode; vm[6].drawNode.next=&vm[7].drawNode;
    vm[4].drawNode.previous=&vm[0].drawNode; vm[4].drawNode.next=&vm[3].drawNode;
    animations=NewAnimations();
    unsigned int ids[5]={0,10,20,999,30}; memcpy(animations->ids,ids,sizeof(ids));
    animations->worker.thread=reinterpret_cast<HANDLE>(1); animations->worker.entry=reinterpret_cast<void *>(2);
    delete animations; animations=0;
    assert(!strcmp(events,"WC") && waits==1 && closes==1);
    for (int i=0;i<8;++i) assert(bool(vm[i].flags.value&0x10000000u)==(i==1 || i==2 || i>=4));
    assert(vm[5].parent==&vm[1] && second->first==&vm[0].updateNode);
    assert(vm[1].drawNode.next==&vm[5].drawNode);
    ResetEvents(0);
}
void ParentCleanup()
{
    ClearRenderers(); ResetEvents(2);
    memset(&chainA,0,sizeof(chainA)); memset(&chainB,0,sizeof(chainB)); memset(&decoyChain,0,sizeof(decoyChain));
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime)); g_MainRuntime.flags=0x8000;
    updateElement=Link(chainA); drawElement=Link(chainB); g_ChainManager=&chainA;
    parent=NewScene(); otherScene=NewScene(); animations=NewAnimations(); spareAnimations=NewAnimations();
    parent->updateChain=updateElement; parent->animations=animations;
    parent->scriptData=script=malloc(16); g_EndingScene=parent; g_EndingAuxiliary=parent;
    for (int i=0;i<4;++i) { documents[i]=new AnimationDocumentView; memset(documents[i],0,sizeof(*documents[i])); }
    replacementDocument=new AnimationDocumentView; spareDocument=new AnimationDocumentView;
    memset(replacementDocument,0,sizeof(*replacementDocument)); memset(spareDocument,0,sizeof(*spareDocument));
    documents[0]->data=static_cast<AnimationChunkHeaderView *>(calloc(1,sizeof(AnimationChunkHeaderView)));
    documents[0]->textureCount=1;
    documents[0]->textures=static_cast<AnimationDocumentTextureView *>(calloc(1,sizeof(AnimationDocumentTextureView)));
    documents[0]->textures[0].texture=reinterpret_cast<IDirect3DTexture9 *>(&texture);
    documents[1]->data=static_cast<AnimationChunkHeaderView *>(secondData=calloc(1,sizeof(AnimationChunkHeaderView)));
    vm[7].updateNode.Reset(&vm[7]); vm[7].file=documents[0]; vm[7].flags.value=0;
    second->first=&vm[7].updateNode;
    Slots(second)->files[28]=documents[0]; Slots(first)->files[29]=documents[1];
    Slots(second)->files[30]=documents[2]; Slots(first)->files[31]=documents[3];
    delete parent; parent=0;
    assert(!strcmp(events,"EUDLVTABCDFO"));
    assert(!g_EndingScene && !g_EndingAuxiliary && !g_MainRuntime.criticalDepth[0]);
    assert(!Slots(second)->files[28] && !Slots(first)->files[29]);
    assert(!Slots(second)->files[30] && !Slots(first)->files[31]);
    assert(!documents[0]->data && !documents[0]->textures);
    ResetEvents(0); delete documents[0]; delete spareDocument; delete spareAnimations;
    ClearRenderers(); delete otherScene;
}
SecondaryDialogueSessionView *session, *replacementSession;
TitleSceneView *oldTitle, *lateTitle;
GameplaySceneView *oldGameplay, *lateGameplay;
ReplaySessionView *oldReplay, *lateReplay;
EndingSceneView *oldEnding, *lateEnding;
void WrapperCleanup()
{
    ClearRenderers(); ResetEvents(3);
    session=new SecondaryDialogueSessionView; replacementSession=new SecondaryDialogueSessionView;
    oldTitle=new TitleSceneView; lateTitle=new TitleSceneView;
    oldGameplay=new GameplaySceneView; lateGameplay=new GameplaySceneView;
    oldReplay=new ReplaySessionView; lateReplay=new ReplaySessionView;
    oldEnding=NewScene(); lateEnding=NewScene();
    g_SecondaryDialogueSession=session; g_TitleScene=oldTitle; g_GameplayScene=oldGameplay;
    g_EndingScene=oldEnding; g_ReplaySession=oldReplay; g_RuntimeSceneLoading=1;
    ReleaseRuntimeSceneOwners(); assert(!strcmp(events,"SstGgeRr") && !g_RuntimeSceneLoading);
    assert(g_SecondaryDialogueSession==replacementSession && !g_TitleScene);
    assert(!g_GameplayScene && !g_ReplaySession && !g_EndingScene);
    ResetEvents(0); delete replacementSession; delete oldTitle; delete oldGameplay; delete oldReplay; delete oldEnding;
    g_SecondaryDialogueSession=0; g_TitleScene=0; g_GameplayScene=0; g_ReplaySession=0; g_EndingScene=0;
    g_RuntimeSceneLoading=9; ReleaseRuntimeSceneOwners(); assert(!g_RuntimeSceneLoading && !eventCount);
}
}
extern "C" DWORD WINAPI WaitForSingleObject(HANDLE handle,DWORD milliseconds)
{
    assert(mode==1 && handle==reinterpret_cast<HANDLE>(1) && milliseconds==200); Event('W'); ++waits;
    assert(animations->worker.stopRequested==1 && !animations->worker.active); return WAIT_OBJECT_0;
}
extern "C" void WINAPI Sleep(DWORD) { assert(false); }
extern "C" BOOL WINAPI CloseHandle(HANDLE handle)
{
    assert(mode==1 && handle==reinterpret_cast<HANDLE>(1)); Event('C'); ++closes;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(second); return FALSE;
}
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION section)
{
    assert(mode==2 && section==&g_MainRuntime.criticalSections[0] && !g_MainRuntime.criticalDepth[0]);
    Event('E'); g_ChainManager=&decoyChain; parent->updateChain=0;
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION section)
{
    assert(mode==2 && section==&g_MainRuntime.criticalSections[0] && g_MainRuntime.criticalDepth[0]==1); Event('L');
}
extern "C" void __cdecl FixtureFree(void *memory)
{
    if (mode==2 && memory==secondData) g_RenderBatch=reinterpret_cast<RenderBatchView *>(second);
    if (mode==2 && memory==script)
    {
        Event('F'); assert(!parent->animations && !Slots(first)->files[31]);
        parent->scriptData=reinterpret_cast<void *>(3); g_EndingScene=otherScene; g_EndingAuxiliary=otherScene;
    }
    free(memory);
}
void __cdecl operator delete(void *memory)
{
    if (mode==1 && memory==animations)
    {
        for (int i=0;i<5;++i) assert(!animations->ids[i]);
        assert(!animations->worker.thread && !animations->worker.entry);
    }
    if (mode==2 && memory)
    {
        if (memory==updateElement)
        {
            Event('U'); assert(!chainA.updateHead.link.next && g_MainRuntime.criticalDepth[0]==1);
            g_ChainManager=&chainB; parent->drawChain=drawElement; g_MainRuntime.flags=0;
        }
        else if (memory==drawElement) { Event('D'); assert(!chainB.updateHead.link.next); g_MainRuntime.flags=0x8000; }
        else if (memory==animations)
        {
            Event('V'); for (int i=0;i<5;++i) assert(!animations->ids[i]);
            parent->animations=spareAnimations; g_RenderBatch=reinterpret_cast<RenderBatchView *>(second);
        }
        else if (memory==replacementDocument) Event('A');
        else if (memory==documents[1]) { Event('B'); Slots(first)->files[29]=spareDocument; }
        else if (memory==documents[2]) { Event('C'); g_RenderBatch=reinterpret_cast<RenderBatchView *>(first); }
        else if (memory==documents[3]) Event('D');
        else if (memory==parent)
        {
            Event('O'); assert(!parent->animations && !parent->scriptData && !g_EndingScene && !g_EndingAuxiliary);
        }
        else assert(false);
    }
    if (mode==3 && memory)
    {
        if (memory==session) Event('s');
        else if (memory==lateTitle)
        {
            assert(!g_TitleScene); Event('t'); g_GameplayScene=lateGameplay;
        }
        else if (memory==lateGameplay) Event('g');
        else if (memory==lateEnding) { Event('e'); g_ReplaySession=lateReplay; }
        else if (memory==lateReplay) { assert(!g_ReplaySession); Event('R'); Event('r'); }
        else assert(false);
    }
    free(memory);
}
void __stdcall DestroyRuntimeSession(SecondaryDialogueSessionView *self)
{
    assert(mode==3 && self==session && !g_RuntimeSceneLoading); Event('S');
    g_SecondaryDialogueSession=replacementSession; g_TitleScene=lateTitle;
}
int __cdecl SaveReplayRecording()
{
    if (mode==3) { assert(!g_GameplayScene); Event('G'); g_EndingScene=lateEnding; }
    return -1; // Bounded recording boundary; no file I/O is performed.
}
int __stdcall InitializeGameplayScene(GameplaySceneView *)
{ abort(); return -1; }
int __stdcall ExecuteAnimationVm(AnimationVmView *)
{
    abort();
    return -1; // Unreachable; VC9 requires a value after the CRT abort declaration.
}
int main()
{
    first=new SceneVmRegistryView; second=new SceneVmRegistryView;
    memset(textureMethods,0,sizeof(textureMethods)); textureMethods[2]=reinterpret_cast<void *>(TextureRelease);
    texture.vtable=textureMethods;
    WorkerConstruction(); AnimationCleanup(); ParentCleanup(); WrapperCleanup();
    ClearRenderers(); delete first; delete second;
    return 0;
}
