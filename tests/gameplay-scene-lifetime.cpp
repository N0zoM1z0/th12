#include "GameplaySceneLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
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
GameplaySceneView *g_GameplayScene;
AsciiSceneView *g_AsciiScene;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;

namespace
{
SceneVmRegistryView *first, *second;
GameplaySceneView *scene, *otherScene;
AsciiSceneView *ascii, *otherAscii;
ChainManagerView managers[5], decoy;
ChainElement *elements[5];
AnimationDocumentView *files[6], *replacement;
void *documentData, *asciiPrimary, *asciiSecondary, *sceneVertices, *failureVertices;
ReplayRecordingWorkspacePrefixView *initialRecording, *lateRecording, *spareRecording;
void *lateHeader, *latePayload;
int mode, initializeResult, waits, closes, count;
char events[128];
void Event(char value) { assert(count<127); events[count++]=value; events[count]=0; }
AnimationDocumentSlotsView *Slots(SceneVmRegistryView *renderer)
{ return reinterpret_cast<AnimationDocumentSlotsView *>(renderer); }
ChainElement *Link(ChainManagerView &manager)
{
    ChainElement *value=new ChainElement; memset(value,0,sizeof(*value));
    value->flags=1; value->link.element=value; value->link.previous=&manager.updateHead.link;
    manager.updateHead.link.next=&value->link; return value;
}
AnimationDocumentView *Document()
{ AnimationDocumentView *value=new AnimationDocumentView; memset(value,0,sizeof(*value)); return value; }
ReplayRecordingWorkspacePrefixView *Recording()
{
    ReplayRecordingWorkspacePrefixView *value=new ReplayRecordingWorkspacePrefixView;
    value->header=malloc(16); value->payload=malloc(16); return value;
}
void DeleteRecording(ReplayRecordingWorkspacePrefixView *value)
{ free(value->header); free(value->payload); operator delete(value); }
void ConstructorExamples()
{
    unsigned char *memory=static_cast<unsigned char *>(malloc(sizeof(AsciiSceneView)+8));
    memset(memory,0xa5,sizeof(AsciiSceneView)+8);
    AsciiSceneView *value=new(memory+4) AsciiSceneView;
    unsigned char *expected=static_cast<unsigned char *>(calloc(1,sizeof(AsciiSceneView)));
    *reinterpret_cast<unsigned int *>(expected+4)=2;
    *reinterpret_cast<int *>(expected+0x18f80)=-1;
    *reinterpret_cast<float *>(expected+0x18f84)=1.0f;
    *reinterpret_cast<float *>(expected+0x18f88)=1.0f;
    *reinterpret_cast<int *>(expected+0x18fa4)=1;
    *reinterpret_cast<int *>(expected+0x18fa8)=1;
    *reinterpret_cast<int *>(expected+0x18fac)=9;
    assert(!memcmp(value,expected,sizeof(*value)) && g_AsciiScene==value);
    assert(value->AsciiSceneView::AllocationSize()==sizeof(*value));
    value->~AsciiSceneView(); assert(!g_AsciiScene);
    for(int i=0;i<4;++i) assert(memory[i]==0xa5 && memory[sizeof(AsciiSceneView)+4+i]==0xa5);
    free(expected); free(memory);
    memory=static_cast<unsigned char *>(malloc(sizeof(GameplaySceneView)+8));
    memset(memory,0xa5,sizeof(GameplaySceneView)+8);
    GameplaySceneView *gameplay=new(memory+4) GameplaySceneView;
    expected=static_cast<unsigned char *>(calloc(1,sizeof(GameplaySceneView)));
    *reinterpret_cast<unsigned int *>(expected)=2;
    assert(!memcmp(gameplay,expected,sizeof(*gameplay)) && g_GameplayScene==gameplay);
    gameplay->~GameplaySceneView(); assert(!g_GameplayScene);
    for(int i=0;i<4;++i) assert(memory[i]==0xa5 && memory[sizeof(GameplaySceneView)+4+i]==0xa5);
    free(expected); free(memory);
}
void FactoryExamples()
{
    initializeResult=0; GameplaySceneView *value=CreateGameplayScene();
    assert(value && g_GameplayScene==value); delete value;
    initializeResult=-7; failureVertices=0;
    value=CreateGameplayScene(); assert(!value && !g_GameplayScene && failureVertices);
    initializeResult=0;
}
void CleanupExample()
{
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime)); memset(managers,0,sizeof(managers));
    memset(&decoy,0,sizeof(decoy)); memset(first,0,sizeof(*first)); memset(second,0,sizeof(*second));
    scene=new GameplaySceneView; otherScene=new GameplaySceneView;
    ascii=new AsciiSceneView; otherAscii=new AsciiSceneView;
    g_GameplayScene=scene; g_AsciiScene=ascii;
    scene->vm.generatedVertices=sceneVertices=malloc(16);
    ascii->primaryVm.generatedVertices=asciiPrimary=malloc(16);
    ascii->secondaryVm.generatedVertices=asciiSecondary=malloc(16);
    scene->worker.thread=reinterpret_cast<HANDLE>(1); scene->worker.entry=reinterpret_cast<void *>(1);
    for(int i=0;i<5;++i) elements[i]=Link(managers[i]);
    scene->updateChain=elements[0]; ascii->updateChain=elements[2];
    g_ChainManager=&managers[0]; g_MainRuntime.flags=0x8000;
    for(int i=0;i<6;++i) files[i]=Document(); replacement=Document();
    files[0]->data=static_cast<AnimationChunkHeaderView *>(documentData=calloc(1,sizeof(AnimationChunkHeaderView)));
    Slots(first)->files[5]=files[0]; Slots(second)->files[6]=files[1]; Slots(first)->files[1]=files[2];
    Slots(second)->files[2]=files[3]; Slots(first)->files[0]=files[4];
    initialRecording=Recording(); lateRecording=Recording(); spareRecording=Recording();
    lateHeader=lateRecording->header; latePayload=lateRecording->payload;
    g_ReplayRecordingWorkspace=initialRecording;
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(first);
    count=waits=closes=0; events[0]=0; mode=1; delete scene; mode=0;
    assert(!strcmp(events,"WCEUDLf561EabcL2eyxAzSHPRVwcO"));
    assert(waits==2 && closes==2 && !g_MainRuntime.criticalDepth[0]);
    assert(g_GameplayScene==otherScene && g_AsciiScene==otherAscii && !g_ReplayRecordingWorkspace);
    for(int i=0;i<5;++i) assert(!managers[i].updateHead.link.next);
    assert(!Slots(first)->files[5] && !Slots(second)->files[6] && !Slots(first)->files[1]);
    assert(!Slots(second)->files[2] && !Slots(first)->files[0] && !Slots(second)->files[0]);
    assert(initialRecording->header && spareRecording->payload);
    DeleteRecording(initialRecording); DeleteRecording(spareRecording);
    delete files[0]; delete otherAscii; delete otherScene;
    scene=0; ascii=0;
}
}
extern "C" DWORD WINAPI WaitForSingleObject(HANDLE handle,DWORD milliseconds)
{
    assert(mode==1 && milliseconds==200 && scene->worker.stopRequested==1 && !scene->worker.active);
    if(!waits++) { assert(handle==reinterpret_cast<HANDLE>(1)); Event('W'); }
    else { assert(waits==2 && handle==reinterpret_cast<HANDLE>(2) && g_GameplayScene==otherScene); Event('w'); }
    return WAIT_OBJECT_0;
}
extern "C" BOOL WINAPI CloseHandle(HANDLE handle)
{
    assert(mode==1);
    if(!closes++) { assert(handle==reinterpret_cast<HANDLE>(1)); Event('C'); }
    else { assert(closes==2 && handle==reinterpret_cast<HANDLE>(2)); Event('c'); }
    return FALSE;
}
extern "C" void WINAPI Sleep(DWORD) { abort(); }
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION section)
{
    assert(mode==1 && section==&g_MainRuntime.criticalSections[0] && !g_MainRuntime.criticalDepth[0]);
    Event('E'); g_ChainManager=&decoy;
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION section)
{
    assert(mode==1 && section==&g_MainRuntime.criticalSections[0] && g_MainRuntime.criticalDepth[0]==1); Event('L');
}
extern "C" void __cdecl FixtureFree(void *memory)
{
    if(mode==1 && memory)
    {
        if(memory==documentData)
        { Event('f'); Slots(first)->files[5]=replacement; g_RenderBatch=reinterpret_cast<RenderBatchView *>(second); }
        else if(memory==asciiSecondary)
        { Event('y'); assert(!g_AsciiScene && !g_GameplayScene); g_AsciiScene=otherAscii; g_GameplayScene=otherScene; }
        else if(memory==asciiPrimary) { Event('x'); assert(g_AsciiScene==otherAscii); }
        else if(memory==lateHeader) { Event('H'); g_ReplayRecordingWorkspace=spareRecording; }
        else if(memory==latePayload) Event('P');
        else if(memory==sceneVertices)
        {
            Event('V'); assert(!g_ReplayRecordingWorkspace && g_GameplayScene==otherScene);
            scene->worker.thread=reinterpret_cast<HANDLE>(2); scene->worker.entry=reinterpret_cast<void *>(2);
        }
        else assert(false);
    }
    free(memory);
}
void __cdecl operator delete(void *memory)
{
    if(mode==1 && memory)
    {
        if(memory==elements[0]) { Event('U'); g_ChainManager=&managers[1]; scene->drawChain=elements[1]; g_MainRuntime.flags=0; }
        else if(memory==elements[1]) { Event('D'); g_ChainManager=&managers[2]; g_MainRuntime.flags=0x8000; }
        else if(memory==elements[2]) { Event('a'); g_ChainManager=&managers[3]; ascii->drawChain=elements[3]; g_MainRuntime.flags=0; }
        else if(memory==elements[3]) { Event('b'); g_ChainManager=&managers[4]; ascii->overlayChain=elements[4]; }
        else if(memory==elements[4]) { Event('c'); g_MainRuntime.flags=0x8000; }
        else if(memory==replacement) Event('5');
        else if(memory==files[1]) { Event('6'); g_RenderBatch=reinterpret_cast<RenderBatchView *>(first); }
        else if(memory==files[2]) { Event('1'); g_RenderBatch=reinterpret_cast<RenderBatchView *>(second); }
        else if(memory==files[3]) { Event('2'); g_RenderBatch=reinterpret_cast<RenderBatchView *>(first); }
        else if(memory==files[4])
        { Event('e'); Slots(second)->files[0]=files[5]; g_RenderBatch=reinterpret_cast<RenderBatchView *>(second); }
        else if(memory==ascii) { Event('A'); assert(g_AsciiScene==otherAscii && !ascii->primaryVm.generatedVertices && !ascii->secondaryVm.generatedVertices); }
        else if(memory==files[5]) Event('z');
        else if(memory==lateRecording) { Event('R'); assert(!lateRecording->header && !lateRecording->payload); }
        else if(memory==scene) { Event('O'); assert(!scene->vm.generatedVertices && !scene->worker.thread && !scene->worker.entry); }
        else assert(false);
    }
    free(memory);
}
int __cdecl SaveReplayRecording()
{
    if(mode==1)
    { Event('S'); assert(g_GameplayScene==otherScene && g_ReplayRecordingWorkspace==initialRecording); g_ReplayRecordingWorkspace=lateRecording; }
    return -1; // Explicit I/O boundary; the actual owner's ignored status is tested.
}
int __stdcall InitializeGameplayScene(GameplaySceneView *value)
{
    assert(value && g_GameplayScene==value && value->flags==2 && !value->vm.generatedVertices && !value->worker.thread);
    if(initializeResult) value->vm.generatedVertices=failureVertices=malloc(16);
    return initializeResult;
}
int main()
{
    first=new SceneVmRegistryView; second=new SceneVmRegistryView;
    memset(first,0,sizeof(*first)); memset(second,0,sizeof(*second));
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(first);
    ConstructorExamples(); FactoryExamples(); CleanupExample(); delete first; delete second; return 0;
}
