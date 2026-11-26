#include "MainRuntimeShutdown.hpp"
#include "PauseRecordRelease.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneRendererWorldBuffer.hpp"
#include "SoundQueue.hpp"
#include "TextSurface.hpp"
#include "Archive.hpp"
#include "PbgResourceSession.hpp"
#include "Chain.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// Test backing covers the larger projection without resizing the maintained root.
extern "C" { RuntimeShutdownStateView FixtureRuntimeStorage; }
unsigned int g_RuntimeShutdownPhase;
RenderBatchView *g_RenderBatch;
SoundManagerQueueView g_SoundManagerQueue;
ArchiveStateView g_GameArchive;
HFONT g_LargeGothicFont, g_SmallGothicFont, g_LargeMinchoFont, g_SmallMinchoFont;
ChainManagerView *g_ChainManager;
struct PauseRecordTimingView { unsigned char unknown000[0x0c]; ChainElement *element; };
PauseRecordTimingView *g_PauseRecordTiming;

// Only the generated-vertex/temporary free boundary is redirected in this build.
#undef free
extern "C" void __cdecl free(void *);
namespace
{
InputDeviceOwnerView inputOwner;
ChainManagerView chain;
ChainElement element;
PauseRecordTimingView initialRecord, replacementRecord, *record;
SceneWorldQuadBufferView *firstRenderer, *secondRenderer;
struct FakeBuffer { void **vtable; } firstBuffer, secondBuffer;
void *bufferMethods[14];
DirectInputSetupMethods deviceMethods;
DirectInput8Methods inputMethods;
DirectInputDeviceView keyboard, lateKeyboard, joystick;
DirectInput8View input, lateInput;
SceneAnimationVmView *vms[5], *releasedVms[3];
void *vertices[3], *temporary;
char events[128]; int eventCount, mode, polls, waits, fonts;
bool active;
int __fastcall Callback(void *) { return 1; }
void Event(char code) { assert(eventCount<127); events[eventCount++]=code; events[eventCount]=0; }
HANDLE WorkerHandle() { return reinterpret_cast<HANDLE>(0x101); }
HFONT Font(int value) { return reinterpret_cast<HFONT>(value); }
ULONG __stdcall BufferRelease(IDirect3DVertexBuffer9 *self)
{
    Event('B'); assert(self==reinterpret_cast<IDirect3DVertexBuffer9 *>(&firstBuffer));
    assert(!g_PauseRecordTiming || g_PauseRecordTiming==&replacementRecord);
    if (mode==1)
    {
        firstRenderer->worldVertices=reinterpret_cast<IDirect3DVertexBuffer9 *>(&secondBuffer);
        g_RenderBatch=reinterpret_cast<RenderBatchView *>(secondRenderer);
    }
    return 7;
}
HRESULT __stdcall Unacquire(DirectInputDeviceView *self)
{
    if (self==&keyboard)
    {
        Event('k'); if (mode==1) inputOwner.keyboard=&lateKeyboard;
    }
    else
    {
        assert(self==&joystick); Event('j');
        if (mode==1) inputOwner.joystick=0;
    }
    return E_FAIL;
}
ULONG __stdcall DeviceRelease(DirectInputDeviceView *self)
{
    if (self==&joystick) { Event('J'); inputOwner.joystick=&keyboard; }
    else
    {
        assert(self==(mode==1 ? &lateKeyboard : &keyboard));
        Event('K'); inputOwner.keyboard=&joystick;
    }
    return 4;
}
ULONG __stdcall InputRelease(DirectInput8View *self)
{
    Event('I'); assert(self==&input && !inputOwner.keyboard && !inputOwner.joystick);
    inputOwner.directInput8=&lateInput; return 3;
}
void Reset(int selected)
{
    mode=selected; active=false;
    memset(&FixtureRuntimeStorage,0,sizeof(FixtureRuntimeStorage));
    assert(reinterpret_cast<void *>(&g_MainRuntime)==&FixtureRuntimeStorage);
    memset(&inputOwner,0,sizeof(inputOwner)); memset(&chain,0,sizeof(chain));
    memset(&element,0,sizeof(element)); element.callback=Callback;
    element.link.element=&element; element.link.previous=&chain.updateHead.link;
    chain.updateHead.link.next=&element.link; g_ChainManager=&chain;
    initialRecord.element=&element; replacementRecord.element=0;
    g_PauseRecordTiming=selected==2 ? 0 : &initialRecord;
    record=selected==2 ? 0 : new PauseRecordTimingView;
    if (record) record->element=&element;
    g_RuntimeShutdownPhase=9;
    g_LargeGothicFont=Font(selected==2 ? 0 : 1);
    g_SmallGothicFont=Font(selected==2 ? 0 : 2);
    g_LargeMinchoFont=Font(selected==2 ? 0 : 3);
    g_SmallMinchoFont=Font(selected==2 ? 0 : 4);
    firstRenderer=new SceneWorldQuadBufferView; secondRenderer=new SceneWorldQuadBufferView;
    firstRenderer->worldVertices=selected==2 ? 0 : reinterpret_cast<IDirect3DVertexBuffer9 *>(&firstBuffer);
    secondRenderer->worldVertices=reinterpret_cast<IDirect3DVertexBuffer9 *>(&secondBuffer);
    g_RenderBatch=reinterpret_cast<RenderBatchView *>(firstRenderer);
    for (int i=0;i<5;++i) vms[i]=selected==2 ? 0 : new SceneAnimationVmView;
    if (selected!=2)
    {
        releasedVms[0]=vms[0]; releasedVms[1]=selected==1 ? vms[3] : vms[1]; releasedVms[2]=vms[2];
        for (int i=0;i<3;++i) releasedVms[i]->generatedVertices=vertices[i]=malloc(16);
        FixtureRuntimeStorage.firstVm=vms[0]; FixtureRuntimeStorage.secondVm=vms[1];
        FixtureRuntimeStorage.thirdVm=vms[2];
        FixtureRuntimeStorage.worker.thread=WorkerHandle();
        FixtureRuntimeStorage.worker.entry=reinterpret_cast<void *>(0x202);
        FixtureRuntimeStorage.temporary=temporary=malloc(16);
        inputOwner.keyboard=&keyboard; inputOwner.joystick=&joystick; inputOwner.directInput8=&input;
    }
    eventCount=polls=waits=fonts=0; events[0]=0; active=true;
}
void Cleanup()
{
    active=false;
    for (int i=0;i<5;++i) delete vms[i];
    delete firstRenderer; delete secondRenderer;
}
}

extern "C" DWORD WINAPI WaitForSingleObject(HANDLE handle,DWORD milliseconds)
{
    Event('W'); assert(handle==WorkerHandle() && milliseconds==200 && g_RuntimeShutdownPhase==2);
    assert(FixtureRuntimeStorage.worker.stopRequested==1 && !FixtureRuntimeStorage.worker.active);
    return waits++ ? WAIT_OBJECT_0 : WAIT_TIMEOUT;
}
extern "C" void WINAPI Sleep(DWORD milliseconds) { Event('S'); assert(milliseconds==1); }
extern "C" BOOL WINAPI CloseHandle(HANDLE handle)
{
    Event('C'); assert(handle==WorkerHandle()); return FALSE;
}
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION) { assert(false); }
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION) { assert(false); }
extern "C" BOOL WINAPI DeleteObject(HGDIOBJ handle)
{
    ++fonts; Event(static_cast<char>('0'+fonts));
    assert(handle==Font(mode==2 ? 0 : mode==1 && fonts==2 ? 9 : fonts));
    if (mode==1 && fonts==1) g_SmallGothicFont=Font(9);
    return FALSE;
}
int __cdecl ProcessSoundQueue()
{
    Event('p'); assert(g_RuntimeShutdownPhase==9);
    return mode==2 ? 0 : ++polls<3;
}
void __cdecl ReleaseRuntimeSceneOwners()
{
    Event('O'); assert(g_RuntimeShutdownPhase==2);
    assert(!FixtureRuntimeStorage.worker.thread && !FixtureRuntimeStorage.worker.entry);
    assert(!FixtureRuntimeStorage.temporary);
    if (mode!=2) { assert(g_PauseRecordTiming==&initialRecord); g_PauseRecordTiming=record; }
}
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *manager,int opcode,int value,const char *text)
{
    Event('Q'); assert(manager==&g_SoundManagerQueue && opcode==4 && !value && !strcmp(text,"dummy"));
    assert(!firstRenderer->worldVertices);
    if (mode==1) assert(g_RenderBatch==reinterpret_cast<RenderBatchView *>(secondRenderer));
}
bool __cdecl ReleaseTextSurface() { Event('X'); return false; }
void __fastcall ReleasePbgResourceSession(PbgResourceSessionView *session)
{
    Event('A'); assert(session==reinterpret_cast<PbgResourceSessionView *>(&g_GameArchive));
    assert(!inputOwner.keyboard && !inputOwner.joystick && !inputOwner.directInput8);
    assert(fonts==4 && !firstRenderer->worldVertices);
    if (mode!=2)
    {
        assert(g_PauseRecordTiming==&replacementRecord && !chain.updateHead.link.next);
        if (mode==1) FixtureRuntimeStorage.secondVm=vms[3];
    }
}
extern "C" void __cdecl FixtureFree(void *memory)
{
    if (active)
    {
        if (memory==temporary)
        {
            Event('T'); assert(!FixtureRuntimeStorage.worker.thread);
            FixtureRuntimeStorage.temporary=reinterpret_cast<void *>(0x303); temporary=0;
        }
        else
        {
            int i=0; while (i<3 && memory!=vertices[i]) ++i; assert(i<3);
            Event(static_cast<char>('a'+i));
            assert(releasedVms[i]->generatedVertices==memory);
            if (i) assert(!FixtureRuntimeStorage.firstVm);
            if (i==2) assert(!FixtureRuntimeStorage.secondVm);
            if (!i && mode==1) FixtureRuntimeStorage.firstVm=vms[4];
            releasedVms[i]->generatedVertices=reinterpret_cast<void *>(0x404);
        }
    }
    free(memory);
}
void __cdecl operator delete(void *memory)
{
    if (active && memory)
    {
        if (memory==record)
        {
            Event('P'); assert(!g_PauseRecordTiming && !element.callback && !chain.updateHead.link.next);
            g_PauseRecordTiming=&replacementRecord; record=0;
        }
        else
        {
            int i=0; while (i<3 && memory!=releasedVms[i]) ++i; assert(i<3);
            Event(static_cast<char>('1'+i)); assert(!releasedVms[i]->generatedVertices);
            for (int j=0;j<5;++j) if (vms[j]==memory) vms[j]=0;
        }
    }
    free(memory);
}
int main()
{
    memset(&deviceMethods,0,sizeof(deviceMethods)); deviceMethods.Release=DeviceRelease;
    deviceMethods.unacquire=reinterpret_cast<void *>(Unacquire);
    keyboard.vtable=lateKeyboard.vtable=joystick.vtable=reinterpret_cast<DirectInputDeviceVtableView *>(&deviceMethods);
    memset(&inputMethods,0,sizeof(inputMethods)); inputMethods.Release=InputRelease;
    input.vtable=lateInput.vtable=&inputMethods;
    memset(bufferMethods,0,sizeof(bufferMethods)); bufferMethods[2]=reinterpret_cast<void *>(BufferRelease);
    firstBuffer.vtable=secondBuffer.vtable=bufferMethods;
    for (int selected=0;selected<3;++selected)
    {
        Reset(selected); assert(ShutdownMainRuntime(&inputOwner)==0);
        const char *expected=selected==0 ? "pppWSWCTOPBQX1234kKjJIAa1b2c3" :
            selected==1 ? "pppWSWCTOPBQX1234kKjIAa1b2c3" : "pOQX1234A";
        assert(!strcmp(events,expected));
        assert(!FixtureRuntimeStorage.firstVm && !FixtureRuntimeStorage.secondVm && !FixtureRuntimeStorage.thirdVm);
        assert(!FixtureRuntimeStorage.temporary && !inputOwner.keyboard && !inputOwner.joystick && !inputOwner.directInput8);
        assert(g_LargeGothicFont==Font(selected==2 ? 0 : 1));
        assert(g_SmallGothicFont==Font(selected==2 ? 0 : selected==1 ? 9 : 2));
        assert(g_LargeMinchoFont==Font(selected==2 ? 0 : 3) && g_SmallMinchoFont==Font(selected==2 ? 0 : 4));
        assert(g_PauseRecordTiming==(selected==2 ? 0 : &replacementRecord));
        if (selected==1) assert(secondRenderer->worldVertices==reinterpret_cast<IDirect3DVertexBuffer9 *>(&secondBuffer));
        Cleanup();
    }
    return 0;
}
