#include "TitleSceneLifetime.hpp"
#include "RuntimeSceneOwners.hpp"
#include "AnimationVmEvents.hpp"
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
TitleSceneView *g_TitleScene;
struct ReplaySessionView { int id; };

namespace
{
SceneVmRegistryView *first, *second;
SceneAnimationVmView root, oldChild, lateChild, decoy;
ChainManagerView chainA, chainB, decoyChain;
ChainElement *updateElement, *drawElement;
TitleSceneView *scene, *other;
AnimationDocumentView *fileA, *fileB, *replacementFile;
ReplaySessionView *replayA, *oldReplayB, *lateReplayB, *lastReplay, *replacementReplayA;
void *initialStorage, *lateStorage;
struct Texture { void **vtable; } texture;
void *textureMethods[22];
char events[128]; int eventCount, waits, closes, replayCalls, notifications;
bool trace;
void Event(char value) { assert(eventCount<127); events[eventCount++]=value; events[eventCount]=0; }
AnimationDocumentSlotsView *Slots(SceneVmRegistryView *renderer)
{ return reinterpret_cast<AnimationDocumentSlotsView *>(renderer); }
int __fastcall Callback(void *) { return 1; }
ChainElement *Link(ChainManagerView &manager)
{
    ChainElement *value=new ChainElement; memset(value,0,sizeof(*value));
    value->flags=1; value->callback=Callback; value->link.element=value;
    value->link.previous=&manager.updateHead.link; manager.updateHead.link.next=&value->link;
    return value;
}
ULONG __stdcall TextureRelease(IDirect3DTexture9 *self)
{
    assert(trace && self==reinterpret_cast<IDirect3DTexture9 *>(&texture)); Event('T');
    Slots(second)->files[24]=replacementFile;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(first); return 0;
}
void __fastcall Notify(AnimationEventVmView *target,int event)
{
    assert(trace && event==1 && replayCalls==3 && !Slots(second)->files[24] && !Slots(first)->files[25]);
    if (target==reinterpret_cast<AnimationEventVmView *>(&root))
    {
        Event('N'); assert(notifications++==0 && !scene->worker.thread);
        assert(scene->pendingStorage==initialStorage); scene->pendingStorage=lateStorage;
        scene->worker.thread=reinterpret_cast<HANDLE>(2); scene->worker.entry=reinterpret_cast<void *>(20);
        root.drawNode.next=&lateChild.drawNode; g_TitleScene=other;
        g_RenderBatch=reinterpret_cast<RenderBatchView *>(first);
    }
    else
    {
        assert(target==reinterpret_cast<AnimationEventVmView *>(&lateChild));
        Event('n'); assert(notifications++==1);
    }
    target->event=9; // Notify stores the requested event after this callback.
}
void ConstructorExample()
{
    unsigned char *memory=static_cast<unsigned char *>(malloc(sizeof(TitleSceneView)+8));
    memset(memory,0xa5,sizeof(TitleSceneView)+8);
    TitleSceneView *value=new(memory+4) TitleSceneView;
    unsigned char *expected=static_cast<unsigned char *>(calloc(1,sizeof(TitleSceneView)));
    *reinterpret_cast<unsigned int *>(expected+4)=2;
    assert(!memcmp(value,expected,sizeof(*value)) && g_TitleScene==value);
    assert(value->TitleSceneView::AllocationSize()==sizeof(*value));
    assert(!value->selection.position.count && !value->selection.wrapEnabled && !value->worker.entry);
    value->~TitleSceneView(); assert(!g_TitleScene);
    for(int i=0;i<4;++i) assert(memory[i]==0xa5 && memory[sizeof(TitleSceneView)+4+i]==0xa5);
    free(expected); free(memory);
    ReleaseTitleScene(); // Null global skips the destructor and deallocation.
}
}
extern "C" DWORD WINAPI WaitForSingleObject(HANDLE handle,DWORD milliseconds)
{
    assert(trace && milliseconds==200 && scene->worker.stopRequested==1 && !scene->worker.active);
    assert(scene->AllocationSize()==sizeof(*scene));
    if (!waits++) { Event('W'); assert(handle==reinterpret_cast<HANDLE>(1) && g_TitleScene==scene); }
    else
    {
        Event('w'); assert(waits==2 && handle==reinterpret_cast<HANDLE>(2));
        assert(!g_TitleScene && !scene->pendingStorage && notifications==2);
    }
    return WAIT_OBJECT_0;
}
extern "C" void WINAPI Sleep(DWORD) { abort(); }
extern "C" BOOL WINAPI CloseHandle(HANDLE handle)
{
    assert(trace);
    if (!closes++)
    {
        Event('C'); assert(handle==reinterpret_cast<HANDLE>(1));
        g_TitleScene=other; g_RenderBatch=reinterpret_cast<RenderBatchView *>(second);
    }
    else
    {
        Event('c'); assert(closes==2 && handle==reinterpret_cast<HANDLE>(2));
        scene->worker.thread=reinterpret_cast<HANDLE>(3); scene->worker.entry=reinterpret_cast<void *>(30);
    }
    return FALSE;
}
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION section)
{
    assert(trace && section==&g_MainRuntime.criticalSections[0] && !g_MainRuntime.criticalDepth[0]);
    Event('E'); g_ChainManager=&decoyChain; scene->updateChain=0;
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION section)
{
    assert(trace && section==&g_MainRuntime.criticalSections[0] && g_MainRuntime.criticalDepth[0]==1); Event('L');
}
void __stdcall DestroyReplaySession(ReplaySessionView *self)
{
    assert(trace);
    if (self==replayA)
    {
        Event('r'); assert(replayCalls++==0);
        scene->replays[0]=replacementReplayA; scene->replays[1]=lateReplayB;
    }
    else if (self==lateReplayB) { Event('s'); assert(replayCalls++==1); scene->replays[99]=lastReplay; }
    else { assert(self==lastReplay); Event('t'); assert(replayCalls++==2); }
}
int __stdcall ExecuteAnimationVm(AnimationVmView *)
{
    abort();
    return -1; // Unreachable; VC9 requires a value after the CRT abort declaration.
}
extern "C" void __cdecl FixtureFree(void *memory)
{
    if (trace && memory==lateStorage)
    {
        Event('F'); assert(notifications==2 && g_TitleScene==other && scene->pendingStorage==lateStorage);
        scene->pendingStorage=reinterpret_cast<void *>(4);
    }
    free(memory);
}
void __cdecl operator delete(void *memory)
{
    if (trace)
    {
        if (memory==updateElement)
        {
            Event('U'); assert(!chainA.updateHead.link.next);
            scene->drawChain=drawElement; g_ChainManager=&chainB; g_MainRuntime.flags=0;
        }
        else if(memory==drawElement) { Event('D'); assert(!chainB.updateHead.link.next); g_MainRuntime.flags=0x8000; }
        else if(memory==replacementFile) Event('A');
        else if(memory==fileB) { Event('B'); g_RenderBatch=reinterpret_cast<RenderBatchView *>(second); }
        else if(memory==replayA) Event('a');
        else if(memory==lateReplayB) Event('b');
        else if(memory==lastReplay) Event('d');
        else if(memory==scene)
        {
            Event('O'); assert(!g_TitleScene && !scene->pendingStorage && !scene->worker.thread && !scene->worker.entry);
            assert(scene->replays[0]==replacementReplayA && scene->replays[1]==lateReplayB && scene->replays[99]==lastReplay);
        }
        else abort();
    }
    free(memory);
}
int main()
{
    first=new SceneVmRegistryView; second=new SceneVmRegistryView;
    memset(first,0,sizeof(*first)); memset(second,0,sizeof(*second));
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(first);
    ConstructorExample();
    other=new TitleSceneView; scene=new TitleSceneView;
    scene->worker.thread=reinterpret_cast<HANDLE>(1); scene->worker.entry=reinterpret_cast<void *>(10);
    memset(&chainA,0,sizeof(chainA)); memset(&chainB,0,sizeof(chainB)); memset(&decoyChain,0,sizeof(decoyChain));
    updateElement=Link(chainA); drawElement=Link(chainB); g_ChainManager=&chainA; scene->updateChain=updateElement;
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime)); g_MainRuntime.flags=0x8000;
    fileA=new AnimationDocumentView; fileB=new AnimationDocumentView; replacementFile=new AnimationDocumentView;
    memset(fileA,0,sizeof(*fileA)); memset(fileB,0,sizeof(*fileB)); memset(replacementFile,0,sizeof(*replacementFile));
    fileA->data=static_cast<AnimationChunkHeaderView *>(calloc(1,sizeof(AnimationChunkHeaderView)));
    fileA->textureCount=1; fileA->textures=static_cast<AnimationDocumentTextureView *>(calloc(1,sizeof(AnimationDocumentTextureView)));
    memset(textureMethods,0,sizeof(textureMethods)); textureMethods[2]=reinterpret_cast<void *>(TextureRelease);
    texture.vtable=textureMethods; fileA->textures[0].texture=reinterpret_cast<IDirect3DTexture9 *>(&texture);
    Slots(second)->files[24]=fileA; Slots(first)->files[25]=fileB;
    replayA=new ReplaySessionView; oldReplayB=new ReplaySessionView; lateReplayB=new ReplaySessionView;
    lastReplay=new ReplaySessionView; replacementReplayA=new ReplaySessionView;
    scene->replays[0]=replayA; scene->replays[1]=oldReplayB;
    scene->pendingStorage=initialStorage=malloc(16); lateStorage=malloc(16);
    root.id=decoy.id=909; root.updateNode.Reset(&root); decoy.updateNode.Reset(&decoy);
    root.drawNode.Reset(&root); oldChild.drawNode.Reset(&oldChild); lateChild.drawNode.Reset(&lateChild);
    root.drawNode.next=&oldChild.drawNode; root.callback=oldChild.callback=lateChild.callback=Notify;
    root.event=oldChild.event=lateChild.event=7; second->first=&root.updateNode; first->first=&decoy.updateNode;
    scene->exitVmId=909; trace=true;
    ReleaseTitleScene();
    assert(!strcmp(events,"WCEUDLTABrasbtdNnFwcO") && waits==2 && closes==2 && replayCalls==3);
    assert(root.event==1 && lateChild.event==1 && oldChild.event==7 && !g_MainRuntime.criticalDepth[0]);
    assert(!Slots(second)->files[24] && !Slots(first)->files[25] && !g_TitleScene);
    assert(!fileA->data && !fileA->textures);
    trace=false; delete fileA; delete oldReplayB; delete replacementReplayA; free(initialStorage);
    delete other; delete first; delete second;
    return 0;
}
