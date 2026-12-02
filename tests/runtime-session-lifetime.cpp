#include "RuntimeSessionLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "EndingSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundQueue.hpp"
#include "AnimationDocument.hpp"
#include "VmBindings.hpp"
#include "ChainRegistration.hpp"
#include "ErrorLog.hpp"
#include "SessionDistortionGateLifetime.hpp"
#include "SessionReplayOwnerLifetime.hpp"
#include "SessionRetention.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#undef free
extern "C" void __cdecl free(void *);

// This projection needs backing beyond the earlier 93Ch MainRuntime view.
extern "C" { SessionMainRuntimePrefixView FixtureRuntimeStorage; }
extern "C" { SessionSettingValueFieldsView FixtureSettingsStorage; }
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection;
SoundManagerQueueView g_SoundManagerQueue;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
ReplaySessionView *g_ReplaySession;
AsciiSceneView *g_AsciiScene;
SecondaryMasterView *g_SecondaryMaster;
StageResourceView *g_StagePrimary, *g_StageSecondary;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryHostFilesView *g_SecondaryActorFiles;
StageDistortionGateView *g_StageDistortionGate;
SessionRetainedPoolPrefixView *g_SessionRetainedPool;
void *g_SessionOwner4510, *g_SessionOwner43e4, *g_SessionOwner44f4;
void *g_SessionOwner4524, *g_SessionOwner4534, *g_SessionOwner43d4, *g_SessionOwner43c4;
void *g_SessionRetainedHostData, *g_SessionRetainedReferencesData;
extern const char g_SessionHostAnimationFilename[]="front.anm";
extern const char g_SessionHostAnimationError[]="unreachable fixture";
extern const char g_SessionActorAnimationFilename[]="unreachable fixture";
extern const char g_SessionActorAnimationError[]="unreachable fixture";
unsigned int g_StageResourceFlags, g_StageVariant, g_NextStageVariant;
unsigned int g_SessionTransitionValue0, g_SessionTransitionValue1, g_EndingAuxiliary;
float g_AnimationTimeScale;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
extern const char g_RuntimeShutdownSoundText[] = "dummy";
ErrorLogBufferView g_RuntimeLog;
extern const char g_StageResourceLoadError[]="unreachable fixture";

namespace
{
SecondaryDialogueSessionView session, replacementSession;
ChainManagerView manager, lateManager;
ChainElement update, draw, replacementDraw;
SessionTaskChainsPrefixView retainedTask, retainedFiles;
ChainElement retainedChains[7];
struct FakeBuffer { void **vtable; } firstBuffer, lateBuffer;
void *bufferMethods[21];
int saved, overlays, enqueued, stopped, statusCalls, cleanupCalls;
int selectedCase, opcode, enters, leaves;
void *initialOwner, *replacementOwner;
bool initialFreed, replaceOwner, replaceBuffer, changeMode, changeFlags;
ReplaySessionView *releasedReplay, *lateOwnedReplay;
SessionReplayOwnerView *observedReplayOwner;
bool lateReplayFreed;
SessionRetainedHostPrefixView retainedHost, lateHost;
SessionRetentionAnimationsPrefixView *releasedAnimations;
AnimationDocumentView *originalDocument, *replacementDocument, *lateDocument;
RenderBatchView *originalRenderer, *replacementRenderer;
SessionHostStorageView *releasedHost;
SessionActorFilesStorageView *releasedActorFiles;
void *actorGeneratedData;
bool actorFilesFreed,actorDataFreed;
SessionRetainedPoolStorageView *releasedPool;
void *poolPrimaryData,*poolSecondaryData;
int poolFreeCount;
void *lowerOwners[5],*lowerBuffers[3];
int lowerFrees,lowerBufferFrees;
bool poolFreed;
void *watchedData, *afterFreeData;
bool watchedFreed, replacementDocumentFreed;
struct FakeTexture { void **vtable; } texture;
void *textureMethods[3];
ULONG __stdcall TextureRelease(IDirect3DTexture9 *self)
{
    assert(selectedCase==7 && self==reinterpret_cast<IDirect3DTexture9 *>(&texture));
    assert(g_SessionOwner43e4==&lateHost && retainedHost.retainedFile==reinterpret_cast<AnimationFileView *>(9));
    reinterpret_cast<AnimationDocumentSlotsView *>(originalRenderer)->files[27]=replacementDocument;
    g_RenderBatch=replacementRenderer;
    retainedHost.data=watchedData;
    retainedHost.retainedFile=reinterpret_cast<AnimationFileView *>(27);
    return 4;
}
SoundEffectRuntimeView *Records()
{ return reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988); }
int __fastcall Callback(void *) { return 1; }
void Attach(ChainElement &element, ChainNode &head)
{
    memset(&element,0,sizeof(element)); element.callback=Callback;
    element.link.element=&element; element.link.previous=&head;
    element.link.next=head.next;
    if (head.next) head.next->previous=&element.link;
    head.next=&element.link;
}
HRESULT __stdcall GetStatus(SoundBufferView *self,DWORD *status)
{
    assert(self==reinterpret_cast<SoundBufferView *>(&firstBuffer));
    ++statusCalls; *status=3; // Even a failed HRESULT leaves a usable status word.
    if (replaceBuffer) Records()[0].buffer=reinterpret_cast<SoundBufferView *>(&lateBuffer);
    return E_FAIL;
}
HRESULT __stdcall Stop(SoundBufferView *self)
{
    ++stopped;
    assert(self==reinterpret_cast<SoundBufferView *>(replaceBuffer ? &lateBuffer : &firstBuffer));
    assert(Records()[0].wasPlaying==1);
    if (changeFlags) g_StageResourceFlags|=1;
    return E_FAIL;
}
void Reset(int which)
{
    memset(lowerOwners,0,sizeof(lowerOwners));memset(lowerBuffers,0,sizeof(lowerBuffers));
    lowerFrees=lowerBufferFrees=0;
    selectedCase=which; saved=overlays=enqueued=stopped=statusCalls=cleanupCalls=0;
    enters=leaves=0; replaceOwner=replaceBuffer=changeMode=changeFlags=false;
    initialOwner=replacementOwner=0; initialFreed=false;
    releasedHost=0; releasedReplay=lateOwnedReplay=0; observedReplayOwner=0; lateReplayFreed=false; releasedAnimations=0; watchedData=afterFreeData=0;
    releasedActorFiles=0;actorGeneratedData=0;actorFilesFreed=actorDataFreed=false;
    releasedPool=0;poolPrimaryData=poolSecondaryData=0;poolFreeCount=0;poolFreed=false;
    watchedFreed=replacementDocumentFreed=false;
    originalDocument=replacementDocument=lateDocument=0;
    memset(&FixtureRuntimeStorage,0,sizeof(FixtureRuntimeStorage));
    assert(reinterpret_cast<void *>(&g_MainRuntime)==&FixtureRuntimeStorage);
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for (int i=0;i<60;++i) Records()[i].wasPlaying=77;
    g_SoundManagerQueue.effects.ids[1]=19;
    g_SecondaryDialogueSession=&session; memset(&session,0,sizeof(session));
    memset(&manager,0,sizeof(manager)); memset(&lateManager,0,sizeof(lateManager));
    g_ChainManager=&manager;
    g_StagePrimary=g_StageSecondary=0; g_ReplaySession=0; g_SecondaryMaster=0;
    g_SecondaryActorReferences=0; g_SecondaryActorFiles=0; g_StageDistortionGate=0;
    g_SessionOwner4510=g_SessionOwner43e4=g_SessionOwner44f4=0;
    g_SessionOwner4524=g_SessionOwner4534=g_SessionOwner43d4=g_SessionOwner43c4=0;
    g_SessionRetainedPool=0;
    g_StageResourceFlags=3; g_StageVariant=2; g_NextStageVariant=3;
    g_SessionTransitionValue0=8; g_SessionTransitionValue1=9; g_AnimationTimeScale=0.25f;
    g_EndingAuxiliary=0; FixtureRuntimeStorage.clearColor=0x12345678;
    bufferMethods[9]=reinterpret_cast<void *>(GetStatus); bufferMethods[18]=reinterpret_cast<void *>(Stop);
    firstBuffer.vtable=lateBuffer.vtable=bufferMethods;
}
void Finish()
{
    assert(saved==1 && !g_SecondaryDialogueSession && g_EndingAuxiliary==1);
    assert(g_AnimationTimeScale==1 && !g_SessionTransitionValue0 && !g_SessionTransitionValue1);
    assert(g_SoundManagerQueue.effects.ids[0]==-1 && g_SoundManagerQueue.effects.ids[1]==19);
    for (int i=1;i<60;++i) assert(!Records()[i].wasPlaying);
    assert(!Records()[59].wasPlaying);
}
}

void __cdecl operator delete(void *pointer)
{
    if (pointer && pointer==initialOwner)
    {
        initialFreed=true;
        if (selectedCase==1)
        {
            assert(lateReplayFreed && observedReplayOwner->replays[0]==releasedReplay);
            assert(observedReplayOwner->replays[24]==lateOwnedReplay && observedReplayOwner->unknown268[0]==0x6a);
        }
    }
    if (pointer && pointer==releasedReplay && replaceOwner)
    {
        observedReplayOwner->replays[24]=lateOwnedReplay;
        g_SessionOwner4510=replacementOwner; releasedHost=new SessionHostStorageView;
        releasedActorFiles=new SessionActorFilesStorageView;
        actorGeneratedData=releasedActorFiles->records[2000].vm.generatedVertices=malloc(4);
        releasedPool=new SessionRetainedPoolStorageView;
        poolPrimaryData=releasedPool->records[2663].primaryVm.generatedVertices=malloc(4);
        poolSecondaryData=releasedPool->records[2663].secondaryVm.generatedVertices=malloc(4);
    }
    if (pointer && pointer==lateOwnedReplay)
    { assert(g_SessionOwner4510==replacementOwner); lateReplayFreed=true; }
    if (pointer && pointer==releasedAnimations)
    {
        assert(retainedHost.animations==releasedAnimations);
        assert(releasedAnimations->unknown000[0x3f]==0x5a);
        for (int i=0;i<8;++i) assert(!releasedAnimations->animationIds[i]);
        if (selectedCase==7) { g_StageResourceFlags=2; g_SessionOwner43e4=&lateHost; }
    }
    if (pointer && pointer==releasedHost) ++cleanupCalls;
    if (pointer && pointer==releasedActorFiles)
    {
        assert(actorDataFreed && !g_SecondaryActorFiles);
        for(int i=0;i<2001;++i)assert(!releasedActorFiles->records[i].vm.generatedVertices);
        actorFilesFreed=true;
    }
    if(pointer && pointer==releasedPool)
    {
        assert(poolFreeCount==2 && !g_SessionRetainedPool);
        assert(!releasedPool->records[2663].primaryVm.generatedVertices && !releasedPool->records[2663].secondaryVm.generatedVertices);
        poolFreed=true;
    }
    if (pointer && pointer==replacementDocument) replacementDocumentFreed=true;
    if(selectedCase==8 && pointer)
        for(int i=0;i<5;++i)if(pointer==lowerOwners[i])
        {
            ++lowerFrees;
            if(i==0)assert(!g_SessionOwner44f4);
            if(i==1)assert(g_SessionOwner4524==reinterpret_cast<void *>(5));
            if(i==2)assert(!g_SessionOwner4534);
            if(i==3)assert(!g_SessionOwner43d4);
            if(i==4)assert(!g_SessionOwner43c4);
        }
    free(pointer);
}
int __cdecl SaveReplayRecording() { ++saved; return -1; }
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file,int script,int layer,const CameraVector *position,unsigned int flags)
{
    ++overlays; assert(file==initialOwner && script==0x12 && layer==0x17 && !flags);
    assert(position->x==480 && position->y==392 && !position->z);
    if (changeMode) { FixtureRuntimeStorage.mode=15; g_NextStageVariant=g_StageVariant; }
    g_AsciiScene=reinterpret_cast<AsciiSceneView *>(replacementOwner);
    return AnimationVmId(0x1234);
}
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *queue,int command,int value,const char *text)
{
    ++enqueued; opcode=command;
    assert(queue==&g_SoundManagerQueue && !value && !strcmp(text,"dummy"));
    assert(!g_SecondaryDialogueSession);
}
// The following owner/service bodies are deliberately bounded fixtures. Their
// private native calling conventions are not asserted by this CRT executable.
void __stdcall DispatchSessionHostEvent(SessionHostStorageView *,int,int) { assert(false); }
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int,const char *) { assert(false); return 0; }
int __stdcall LoadSessionHostState(SessionHostStorageView *) { assert(false); return -1; }
int __fastcall SessionHostUpdateCallback(void *) { assert(false); return 0; }
int __fastcall SessionHostDrawCallback(void *) { assert(false); return 0; }
int __fastcall SessionHostOverlayCallback(void *) { assert(false); return 0; }
int __fastcall SessionActorFilesUpdateCallback(void *) { assert(false); return 0; }
int __fastcall SessionActorFilesDrawCallback(void *) { assert(false); return 0; }
int __fastcall SessionRetainedPoolUpdateCallback(void *) { assert(false); return 0; }
int __fastcall SessionRetainedPoolDrawCallback(void *) { assert(false); return 0; }
int __fastcall SessionDistortionUpdateCallback(void *) { assert(false); return 0; }
int __fastcall SessionDistortionDrawCallback(void *) { assert(false); return 0; }
int __fastcall SessionReplayOwnerUpdateCallback(void *) { assert(false); return 0; }
int __fastcall SessionReplayOwnerDrawCallback(void *) { assert(false); return 0; }
extern "C" void __cdecl FixtureFree(void *pointer)
{
    if(selectedCase==8 && pointer)
        for(int i=0;i<3;++i)if(pointer==lowerBuffers[i])
        {
            ++lowerBufferFrees;
            if(i==0){assert(!g_SessionOwner4524);g_SessionOwner4524=reinterpret_cast<void *>(5);}
            else assert(!g_SessionOwner43c4);
        }
    if(pointer && pointer==poolSecondaryData)
    { assert(selectedCase==1 && !g_SessionRetainedPool && poolFreeCount==0);++poolFreeCount; }
    if(pointer && pointer==poolPrimaryData)
    { assert(selectedCase==1 && !g_SessionRetainedPool && poolFreeCount==1);++poolFreeCount; }
    if(pointer && pointer==actorGeneratedData)
    { assert(selectedCase==1 && !g_SecondaryActorFiles);actorDataFreed=true; }
    if (pointer && pointer==watchedData)
    {
        assert(selectedCase==7 && retainedHost.retainedFile==0 && retainedHost.data==pointer);
        watchedFreed=true;
        retainedHost.data=afterFreeData;
    }
    free(pointer);
}
// Startup/script lookup paths are linked but must never run in lifetime cases.
int __fastcall StageSceneUpdateCallback(void *) { assert(false); return 0; }
int __fastcall StageSceneDrawCallback(void *) { assert(false); return 0; }
int __fastcall StageSceneOverlayCallback(void *) { assert(false); return 0; }
int __stdcall LoadStageSceneStorage(StageSceneStorageView *,const char *) { assert(false); return -1; }
const char *__cdecl AppendLog(LogBufferView *,const char *,...) { assert(false); return 0; }
const char *__cdecl AppendErrorLog(ErrorLogBufferView *,const char *,...) { assert(false); return 0; }
SecondaryInstruction *__stdcall FindSecondarySubroutine(SecondaryProgramView *,const char *) { assert(false); return 0; }
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION critical)
{
    assert(critical==&g_MainRuntime.criticalSections[0]); ++enters;
    if (selectedCase==1)
    {
        g_ChainManager=&lateManager; // Update removal must still use captured manager.
        session.drawChain=&replacementDraw;
    }
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION critical)
{ assert(critical==&g_MainRuntime.criticalSections[0]); ++leaves; }

int main()
{
    g_RenderBatch=static_cast<RenderBatchView *>(calloc(1,0x88ed54));
    assert(g_RenderBatch);
    // Ordinary cleanup: captured allocation, newly published later owner, fresh
    // draw-chain field, captured manager and buffer replacement after GetStatus.
    Reset(1); replaceOwner=replaceBuffer=changeFlags=true;
    SessionReplayOwnerView *ownedReplays=new SessionReplayOwnerView;
    releasedReplay=new ReplaySessionView;
    ownedReplays->replays[0]=releasedReplay;
    lateOwnedReplay=new ReplaySessionView; observedReplayOwner=ownedReplays;
    ownedReplays->unknown268[0]=0x6a;
    initialOwner=ownedReplays; replacementOwner=malloc(4);
    new SessionDistortionGateStorageView;
    Attach(update,manager.updateHead.link); Attach(draw,manager.drawHead.link);
    Attach(replacementDraw,lateManager.drawHead.link);
    session.updateChain=&update; session.drawChain=&draw; g_MainRuntime.flags=0x8000;
    FixtureRuntimeStorage.settings=0x10;
    Records()[0].buffer=reinterpret_cast<SoundBufferView *>(&firstBuffer);
    DestroyRuntimeSession(&session); Finish();
    assert(initialFreed && !g_SessionOwner4510 && cleanupCalls==1 && !g_StageDistortionGate);
    assert(actorFilesFreed && actorDataFreed && !g_SecondaryActorFiles);
    assert(poolFreed && poolFreeCount==2 && !g_SessionRetainedPool);
    assert(!manager.updateHead.link.next && manager.drawHead.link.next==&draw.link);
    assert(!lateManager.drawHead.link.next && enters==2 && leaves==2 && !g_MainRuntime.criticalDepth[0]);
    assert(enqueued==1 && opcode==4 && stopped==1 && statusCalls==1 && !FixtureRuntimeStorage.clearColor);
    free(replacementOwner);

    // The overlay captures ASCII, while the parent reloads mode/stage afterwards.
    Reset(2); FixtureRuntimeStorage.mode=10; changeMode=true;
    AsciiSceneView *ascii=static_cast<AsciiSceneView *>(calloc(1,sizeof(AsciiSceneView)));
    AsciiSceneView *other=static_cast<AsciiSceneView *>(calloc(1,sizeof(AsciiSceneView)));
    initialOwner=malloc(4); replacementOwner=other; ascii->transitionFile=initialOwner; g_AsciiScene=ascii;
    ReplaySessionView *replay=new ReplaySessionView; g_ReplaySession=replay;
    g_SecondaryMaster=new SecondaryMasterView;
    DestroyRuntimeSession(&session); Finish();
    assert(overlays==1 && ascii->transitionVmId==0x1234 && !other->transitionVmId);
    assert(g_ReplaySession==replay && g_StageResourceFlags==1 && enqueued==1 && opcode==3);
    assert(!FixtureRuntimeStorage.clearColor); delete replay; delete g_SecondaryMaster;
    free(ascii); free(other); free(initialOwner);

    // Retention clears exactly the large record range and selected chain bits.
    Reset(3); FixtureRuntimeStorage.mode=12;
    ascii=static_cast<AsciiSceneView *>(calloc(1,sizeof(AsciiSceneView))); g_AsciiScene=ascii;
    ascii->transitionVmId=7; // Existing overlay is reused.
    memset(&retainedTask,0,sizeof(retainedTask)); memset(&retainedFiles,0,sizeof(retainedFiles));
    for (int i=0;i<7;++i) { memset(&retainedChains[i],0,sizeof(ChainElement)); retainedChains[i].flags=6; }
    retainedTask.updateChain=&retainedChains[0]; retainedTask.drawChain=&retainedChains[1];
    retainedFiles.updateChain=&retainedChains[2]; retainedFiles.drawChain=&retainedChains[3];
    g_SessionOwner4510=&retainedTask; g_SecondaryActorFiles=reinterpret_cast<SecondaryHostFilesView *>(&retainedFiles);
    replay=new ReplaySessionView; g_ReplaySession=replay;
    replay->updateChain=&retainedChains[4]; replay->auxiliaryChain=&retainedChains[5]; replay->drawChain=&retainedChains[6];
    SessionRetainedPoolStorageView *retainedPoolStorage=new SessionRetainedPoolStorageView;
    g_SessionRetainedPool=reinterpret_cast<SessionRetainedPoolPrefixView *>(retainedPoolStorage);
    memset(g_SessionRetainedPool,0x7b,sizeof(*g_SessionRetainedPool));
    StageSceneStorageView *primary=new StageSceneStorageView;
    g_StagePrimary=reinterpret_cast<StageResourceView *>(primary);
    g_StageSecondary=reinterpret_cast<StageResourceView *>(new StageSceneStorageView);
    memset(&retainedHost,0,sizeof(retainedHost));
    retainedHost.retainedFile=reinterpret_cast<AnimationFileView *>(9); retainedHost.data=malloc(16); g_SessionOwner43e4=&retainedHost;
    DestroyRuntimeSession(&session); Finish();
    assert(!retainedHost.retainedFile && !retainedHost.data && !retainedHost.animations);
    assert(g_StageSecondary==g_StagePrimary && g_StagePrimary==reinterpret_cast<StageResourceView *>(primary));
    assert(!cleanupCalls && !enqueued && g_StageResourceFlags==2 && overlays==0);
    for (int i=0;i<7;++i) assert(retainedChains[i].flags==(i==4 ? 6u : 4u));
    for (unsigned int i=0;i<sizeof(g_SessionRetainedPool->records);++i) assert(!g_SessionRetainedPool->records[i]);
    assert(g_SessionRetainedPool->unknown000[0x13]==0x7b && g_SessionRetainedPool->unknown666fd4==0x7b7b7b7b);
    assert(g_SessionRetainedPool->unknown666fdc==0x7b7b7b7b && !g_SessionRetainedPool->count && !g_SessionRetainedPool->cursor);
    assert(FixtureRuntimeStorage.clearColor==0xff000000);
    replay->updateChain=replay->auxiliaryChain=replay->drawChain=0; delete replay;
    retainedPoolStorage->updateChain=retainedPoolStorage->drawChain=0;
    delete retainedPoolStorage; delete primary; free(ascii);

    // A differing next stage in mode 14 updates the actual settings projection.
    Reset(4); FixtureRuntimeStorage.mode=14; g_SessionSettings.continueCount=8;
    ascii=static_cast<AsciiSceneView *>(calloc(1,sizeof(AsciiSceneView)));
    ascii->transitionVmId=7; g_AsciiScene=ascii;
    g_SecondaryMaster=new SecondaryMasterView;
    DestroyRuntimeSession(&session); Finish();
    assert(g_SessionSettings.continueCount==9 && g_StageResourceFlags==9 && !overlays);
    assert(!FixtureRuntimeStorage.clearColor); delete g_SecondaryMaster; free(ascii);

    // Actual factories register the two independent priorities and preserve
    // the constructor-then-memset behavior of both physical owners.
    Reset(5);
    StageDistortionGateView *gate=CreateSessionDistortionGate();
    SessionDistortionGateStorageView *gateStorage=reinterpret_cast<SessionDistortionGateStorageView *>(gate);
    ownedReplays=CreateSessionReplayOwner();
    assert(gate==g_StageDistortionGate && g_SessionOwner4510==ownedReplays);
    assert(gateStorage->stateFlags==2 && ownedReplays->stateFlags==2);
    assert(gateStorage->time.previous==-1 && gateStorage->time.scale==&g_AnimationTimeScale);
    assert(ownedReplays->firstTime.previous==-1 && ownedReplays->secondTime.previous==-1);
    assert(!ownedReplays->firstState.unknown008 && !ownedReplays->secondState.unknown008);
    assert(!ownedReplays->firstState.unknown0d0 && !ownedReplays->secondState.unknown0d0);
    assert(manager.updateHead.link.next==&ownedReplays->updateChain->link);
    assert(ownedReplays->updateChain->priority==9 && gateStorage->updateChain->priority==23);
    assert(manager.drawHead.link.next==&gateStorage->drawChain->link);
    assert(gateStorage->drawChain->priority==10 && ownedReplays->drawChain->priority==61);
    assert(gateStorage->updateChain->context==gate && ownedReplays->drawChain->context==ownedReplays);
    DestroySessionOwner4510(ownedReplays); operator delete(ownedReplays);
    DestroySessionDistortionGate(gate); operator delete(gateStorage);
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
    assert(!g_SessionOwner4510 && !g_StageDistortionGate);

    // Retention always releases all eight IDs, even when flag 1 preserves
    // the document, retained-file pointer and raw data. The free boundary sees cleared IDs.
    Reset(6); g_StageResourceFlags=1;
    memset(&retainedHost,0,sizeof(retainedHost)); retainedHost.retainedFile=reinterpret_cast<AnimationFileView *>(9);
    retainedHost.data=malloc(16); g_SessionOwner43e4=&retainedHost;
    releasedAnimations=new SessionRetentionAnimationsPrefixView;
    memset(releasedAnimations,0x5a,sizeof(*releasedAnimations)); retainedHost.animations=releasedAnimations;
    AnimationBindingVmView bound[8]; AnimationBindingNodeView nodes[8];
    memset(bound,0,sizeof(bound));
    for (int i=0;i<8;++i)
    {
        bound[i].id=i+1; bound[i].flags=0x60;
        nodes[i].vm=&bound[i]; nodes[i].next=i==7 ? 0 : &nodes[i+1];
        releasedAnimations->animationIds[i]=i+1;
    }
    reinterpret_cast<AnimationBindingListsView *>(g_RenderBatch)->first=nodes;
    AnimationDocumentSlotsView *slots=reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
    originalDocument=new AnimationDocumentView; memset(originalDocument,0,sizeof(*originalDocument)); slots->files[27]=originalDocument;
    PrepareSessionRetention();
    assert(!retainedHost.animations && retainedHost.retainedFile==reinterpret_cast<AnimationFileView *>(9) && retainedHost.data && slots->files[27]==originalDocument);
    for (int i=0;i<8;++i) assert(bound[i].flags==0x10000060);
    free(retainedHost.data); delete originalDocument; slots->files[27]=0;
    reinterpret_cast<AnimationBindingListsView *>(g_RenderBatch)->first=0;

    // The child free changes flags/global host before the resource decision.
    // Texture release replaces the captured slot, renderer and data pointer.
    Reset(7); g_StageResourceFlags=9;
    memset(&retainedHost,0,sizeof(retainedHost)); memset(&lateHost,0,sizeof(lateHost));
    retainedHost.retainedFile=reinterpret_cast<AnimationFileView *>(9); void *oldData=malloc(16); retainedHost.data=oldData;
    g_SessionOwner43e4=&retainedHost;
    releasedAnimations=new SessionRetentionAnimationsPrefixView;
    memset(releasedAnimations,0x5a,sizeof(*releasedAnimations));
    memset(releasedAnimations->animationIds,0,sizeof(releasedAnimations->animationIds));
    retainedHost.animations=releasedAnimations;
    originalRenderer=g_RenderBatch; replacementRenderer=static_cast<RenderBatchView *>(calloc(1,0x88ed54));
    originalDocument=new AnimationDocumentView; memset(originalDocument,0,sizeof(*originalDocument));
    replacementDocument=new AnimationDocumentView; memset(replacementDocument,0,sizeof(*replacementDocument));
    lateDocument=new AnimationDocumentView; memset(lateDocument,0,sizeof(*lateDocument));
    slots=reinterpret_cast<AnimationDocumentSlotsView *>(originalRenderer); slots->files[27]=originalDocument;
    reinterpret_cast<AnimationDocumentSlotsView *>(replacementRenderer)->files[27]=lateDocument;
    originalDocument->data=static_cast<AnimationChunkHeaderView *>(malloc(16));
    originalDocument->textureCount=1;
    originalDocument->textures=static_cast<AnimationDocumentTextureView *>(calloc(1,sizeof(AnimationDocumentTextureView)));
    textureMethods[2]=reinterpret_cast<void *>(TextureRelease); texture.vtable=textureMethods;
    originalDocument->textures[0].texture=reinterpret_cast<IDirect3DTexture9 *>(&texture);
    watchedData=malloc(16); afterFreeData=malloc(16);
    PrepareSessionRetention();
    assert(watchedFreed && replacementDocumentFreed && !retainedHost.data && !retainedHost.retainedFile && !retainedHost.animations);
    assert(g_SessionOwner43e4==&lateHost && !slots->files[27]);
    assert(g_RenderBatch==replacementRenderer && reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[27]==lateDocument);
    assert(!originalDocument->data && !originalDocument->textures);
    free(oldData); free(afterFreeData); delete originalDocument; delete lateDocument;
    free(replacementRenderer); g_RenderBatch=originalRenderer;

    // Continue saturation is signed and does not collapse negative values to 0.
    SessionSettingsPrefixView settings={0}; settings.continueCount=8; settings.RegisterContinue(); assert(settings.continueCount==9);
    settings.RegisterContinue(); assert(settings.continueCount==9);
    settings.continueCount=-3; settings.RegisterContinue(); assert(settings.continueCount==-2);
    // All five actual lower bodies execute through the real session parent.
    // Physical-view fixtures; the popup owner's constructor is now recovered.
    Reset(8);
    reinterpret_cast<AnimationBindingListsView *>(g_RenderBatch)->first=0;
    reinterpret_cast<AnimationBindingListsView *>(g_RenderBatch)->second=0;
    SessionListOwner44f4PrefixView *list=new SessionListOwner44f4PrefixView;
    memset(list,0,sizeof(*list));lowerOwners[0]=g_SessionOwner44f4=list;
    SessionVmOwner4524PrefixView *vm=new SessionVmOwner4524PrefixView;
    memset(vm,0,sizeof(*vm));lowerOwners[1]=g_SessionOwner4524=vm;
    lowerBuffers[0]=vm->vm.generatedVertices=malloc(4);
    SessionThreeChainOwner4534PrefixView *three=new SessionThreeChainOwner4534PrefixView;
    memset(three,0,sizeof(*three));lowerOwners[2]=g_SessionOwner4534=three;
    SessionFileOwner43d4PrefixView *file=new SessionFileOwner43d4PrefixView;
    memset(file,0,sizeof(*file));lowerOwners[3]=g_SessionOwner43d4=file;
    SessionVmOwner43c4View *full=new SessionVmOwner43c4View;
    memset(full,0,sizeof(*full));lowerOwners[4]=g_SessionOwner43c4=full;
    lowerBuffers[1]=full->data=malloc(4);lowerBuffers[2]=full->vm.generatedVertices=malloc(4);
    DestroyRuntimeSession(&session);Finish();
    assert(lowerFrees==5 && lowerBufferFrees==3);
    assert(g_SessionOwner4524==reinterpret_cast<void *>(5));
    free(g_RenderBatch);
    return 0;
}
