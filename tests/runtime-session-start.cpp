#include "RuntimeSessionStart.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "SessionStartupServices.hpp"
#include "ReplayStartup.hpp"
#include "ReplayStageReuse.hpp"
#include "SessionReferencesInitialization.hpp"
#include "SessionHostState.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "SessionOwner44f4Initialization.hpp"
#include "SessionReplayOwnerLifetime.hpp"
#include "ActorPopupCreation.hpp"
#include "SessionOwner4534Initialization.hpp"
#include "SessionOwner43d4Initialization.hpp"
#include "SessionOwner43c4Initialization.hpp"
#include "SessionDistortionGateLifetime.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "PauseRecordRelease.hpp"
#include "MusicWaveRequest.hpp"
#include "SoundQueue.hpp"
#include "AnimationVmArguments.hpp"
#include "ChainRegistration.hpp"
#include <assert.h>
#include <limits.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Full fixture allocations back the maintained partial physical declarations.
extern "C" {
    RuntimeSessionStartSettingsView RuntimeStartSettingsStorage;
    union {double align;unsigned char bytes[0x940];} RuntimeStartMainStorage;
}
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_RuntimeStartSettingsStorage")
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=_RuntimeStartMainStorage")
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
SecondaryActorReferencesView *g_SecondaryActorReferences;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
PauseRecordTimingView *g_PauseRecordTiming;
SoundManagerQueueView g_SoundManagerQueue;
float g_AnimationTimeScale=0.25f;
RandomStateView g_PrimaryRandomState,g_TextRandomState;
unsigned int g_StageVariant,g_StageResourceFlags,g_EndingAuxiliary,g_SessionTransitionValue0,g_SessionTransitionValue1;
int g_SessionHostPrimarySelection,g_SessionHostSecondarySelection,g_SecondaryActorDifficulty;
void *g_SessionOwner43e4;
const char **g_SessionHostAssetTable;
AnimationVmId g_RuntimeLoadingAnimations[]={AnimationVmId(31),AnimationVmId(32),AnimationVmId(33)};
int g_RuntimeLoadingGate;
const int g_SessionStartupValueB0[]={16777217,-17,20000001,23,9};
const int g_SessionStartupValueB4[]={13,-19,5,7,11};
int __stdcall RealAddToUpdateChain(ChainElement *,int);
int __stdcall RealAddToDrawChain(ChainElement *,int);

namespace
{
enum { Notify=1,Execute,Bombs,References,Refresh,UpdateRegister,DrawRegister,Replay,Stage,Host,Files,
    Pool,Laser,ReplayOwner,Popups,Owner4534,Reuse,LoadHost,Master,ResetMaster,Owner43d4,Owner43c4,
    Distortion,Dummy,Wave0,Wave1,Signal1,Signal2 };
RuntimeSessionStartView owners[2],beforeOwner[2];
RuntimeSessionStartPauseView pauseState,beforePause;
RuntimeSessionStartSettingsView beforeSettings,wantedSettings;
AnimationEventVmView animations[2];
ChainElement oldChains[2],replacementChain;
ChainManagerView manager;
ScoreRecordingWorkspaceView *workspace;
unsigned int beforeCounts[7];
int rendererWords[2],events[128],eventCount,failService,throwService,allocationCalls,failAllocation,cases;
void *allocated[2];int allocationCount;
bool tracking,mutateNotify,mutateFactories,mutateBombs,mutateReferences,mutateRefresh,throwSignal;
bool waitRenderer,abortWait,waitSound,lateTransition,replaceOnCancel,flipOn60,reuseAfterRefresh;
int sleeps[3],factoryOrdinal;float customScale=0.5f;
unsigned int beforeResource;RandomStateView beforePrimary,beforeText;
const char *assetRows[3][6]={
    {"raw0","stage0","unused0","script0","wave00","wave01"},
    {"raw1","stage1","unused1","script1","wave10","wave11"},
    {"raw2","stage2","unused2","script2","wave20","wave21"}};
RuntimeSessionStartSettingsView &S(){return RuntimeStartSettingsStorage;}
RuntimeSessionStartMainView &M(){return *reinterpret_cast<RuntimeSessionStartMainView *>(&g_MainRuntime);}
RuntimeWorkerView &W(){return reinterpret_cast<RuntimeSessionWorkerFieldsView *>(&g_MainRuntime)->worker;}
int &LoadingState(){return reinterpret_cast<RuntimeLoadingPresentationView *>(&g_MainRuntime)->state;}
void Push(int event){assert(eventCount<128);events[eventCount++]=event;}
bool Service(int event)
{
    Push(event);if(event==throwService)throw 52;
    return event!=failService;
}
void *__stdcall Factory(int event)
{
    ++factoryOrdinal;
    if(!Service(event))return 0;
    if(mutateFactories)
    {
        g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&owners[1]);
        if(event==Replay)g_SessionHostAssetTable=assetRows[1];
    }
    return reinterpret_cast<void *>(0x10000+event*0x100);
}
void __fastcall NotifyAnimation(AnimationEventVmView *vm,int event)
{
    assert(vm==&animations[0] && event==2 && vm->event==-3);Push(Notify);
    if(mutateNotify)M().animation=&animations[1];
}
void Reset(bool newSession=true,unsigned int flags=0,int mode=0,bool initialized=false)
{
    tracking=false;for(int i=0;i<allocationCount;++i)free(allocated[i]);allocationCount=allocationCalls=0;
    memset(owners,0xa5,sizeof(owners));memset(oldChains,0,sizeof(oldChains));memset(&manager,0,sizeof(manager));
    memset(&RuntimeStartMainStorage,0,sizeof(RuntimeStartMainStorage));
    InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);g_MainRuntime.flags=0x8000;
    memset(&S(),0x5a,sizeof(S()));S().highScore=123;S().score=77;S().power=321;
    S().values.values[0]=4;S().values.values[1]=5;S().values.values[2]=6;S().values.count=3;S().values.phase=2;S().values.reset=91;S().values.lastMatch=-7;
    S().time.flags=initialized?0x41:0x40;S().time.scale=&customScale;
    S().bombFragments=3;S().livesSetting=0;S().continueCount=7;S().value78=0;S().powerLimit=400;S().step=100;
    for(int i=0;i<2;++i)
    {
        owners[i].flags=0x100;owners[i].mode=mode;owners[i].updateChain=&oldChains[0];owners[i].drawChain=&oldChains[1];
        owners[i].time.flags=initialized?0x21:0x20;owners[i].time.scale=&customScale;
    }
    oldChains[0].flags=0x40;oldChains[1].flags=0x80;replacementChain.flags=0x400;
    g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&owners[0]);
    g_SecondaryActorReferences=reinterpret_cast<SecondaryActorReferencesView *>(0x34560000);
    g_ChainManager=&manager;g_StageVariant=2;g_StageResourceFlags=flags;
    g_SessionHostPrimarySelection=0;g_SessionHostSecondarySelection=0;g_SecondaryActorDifficulty=0;
    g_SessionOwner43e4=reinterpret_cast<void *>(0x67890000);g_SessionHostAssetTable=assetRows[0];
    memset(animations,0,sizeof(animations));animations[0].callback=NotifyAnimation;animations[0].event=-3;animations[1].event=-5;
    M().animation=&animations[0];M().newSession=newSession?0x100:0;
    for(int i=0;i<15;++i)M().snapshot[i]=0x87650000+i;
    rendererWords[0]=rendererWords[1]=-1;g_RenderBatch=reinterpret_cast<RenderBatchView *>(&rendererWords[0]);
    memset(&pauseState,0xa5,sizeof(pauseState));g_PauseRecordTiming=reinterpret_cast<PauseRecordTimingView *>(&pauseState);
    memset(workspace,0,sizeof(*workspace));g_ReplayRecordingWorkspace=workspace;
    for(int c=0;c<7;++c)
    {
        workspace->records[c].count=20+c;
        for(int d=0;d<5;++d){workspace->records[c].entries[d][0].score=1000+c*100+d;workspace->records[c].entries[d][0].rank=static_cast<signed char>(-5+d);}
    }
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    for(int i=0;i<3;++i)g_RuntimeLoadingAnimations[i].value=31+i;
    LoadingState()=1;g_RuntimeLoadingGate=9;W().active=8;W().stopRequested=4;
    g_EndingAuxiliary=81;g_SessionTransitionValue0=82;g_SessionTransitionValue1=83;
    memset(&g_PrimaryRandomState,0x3c,sizeof(g_PrimaryRandomState));memset(&g_TextRandomState,0x4d,sizeof(g_TextRandomState));
    g_AnimationTimeScale=0.25f;
    eventCount=factoryOrdinal=failService=throwService=failAllocation=0;
    memset(sleeps,0,sizeof(sleeps));mutateNotify=mutateFactories=mutateBombs=mutateReferences=mutateRefresh=throwSignal=false;
    waitRenderer=abortWait=waitSound=lateTransition=replaceOnCancel=flipOn60=reuseAfterRefresh=false;
}
void Snapshot()
{
    memcpy(beforeOwner,owners,sizeof(owners));beforeSettings=S();wantedSettings=S();beforePause=pauseState;
    beforePrimary=g_PrimaryRandomState;beforeText=g_TextRandomState;beforeResource=g_StageResourceFlags;
    for(int i=0;i<7;++i)beforeCounts[i]=workspace->records[i].count;
}
int Run()
{Snapshot();tracking=true;int result=StartRuntimeSession();tracking=false;return result;}
void TimerExpected(SceneVmTimer &timer)
{if(!(timer.flags&1)){timer.flags|=1;timer.scale=&g_AnimationTimeScale;}timer.previous=-1;timer.current=0;timer.fraction=0;}
void SettingsExpected(bool fresh,int difficulty,int stage,unsigned int resources)
{
    wantedSettings.transition7c=0;wantedSettings.transition80=0;
    if(fresh)
    {
        wantedSettings.highScore=static_cast<int>(workspace->records[0].entries[stage==7?4:0][0].score);
        wantedSettings.highScoreContinueCount=workspace->records[0].entries[stage==7?4:0][0].rank;
        if(!(resources&8))wantedSettings.continueCount=0;
        wantedSettings.value9c=0;wantedSettings.score=0;wantedSettings.bombs=2;
        wantedSettings.valueb0=static_cast<int>(static_cast<unsigned int>(g_SessionStartupValueB0[difficulty])*100u);
        wantedSettings.valueb4=static_cast<int>(static_cast<unsigned int>(g_SessionStartupValueB4[difficulty])*100u);
        float divided=static_cast<float>(wantedSettings.valueb0/100.0);
        wantedSettings.value38=static_cast<int>(divided*100.0);wantedSettings.bombFragments=0;
        wantedSettings.values.values[0]=wantedSettings.values.values[1]=wantedSettings.values.values[2]=0;
        wantedSettings.values.count=wantedSettings.values.phase=0;wantedSettings.lifeFragments=0;
        wantedSettings.lives=resources&0x10?(wantedSettings.livesSetting?wantedSettings.livesSetting-1:9):2;
        int power=stage<=1 || stage==7?0:resources&8?400:200;
        if(power>wantedSettings.powerLimit)power=wantedSettings.powerLimit;else if(power<wantedSettings.step)power=wantedSettings.step;
        wantedSettings.power=power;wantedSettings.extendIndex=0;wantedSettings.adjustment=resources&8?-512:0;
    }
    else if(wantedSettings.score>wantedSettings.highScore)wantedSettings.highScore=wantedSettings.score;
    TimerExpected(wantedSettings.time);
}
void CheckCommon()
{
    assert(!memcmp(&g_PrimaryRandomState,&beforePrimary,sizeof(beforePrimary)) && !memcmp(&g_TextRandomState,&beforeText,sizeof(beforeText)));
    assert(!memcmp(&owners[1],&beforeOwner[1],sizeof(owners[1])));
    assert(!g_MainRuntime.criticalDepth[0]);DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);++cases;
}
void CheckOwner(bool succeeded,bool chains,bool timer,bool copied)
{
    RuntimeSessionStartView expected=beforeOwner[0];expected.flags|=4;
    if(succeeded)expected.flags&=~4u;else expected.flags|=8;
    if(chains)
    {
        expected.updateChain=static_cast<ChainElement *>(allocated[0]);expected.drawChain=static_cast<ChainElement *>(allocated[1]);
        assert(expected.updateChain->priority==10 && expected.drawChain->priority==57);
        assert(expected.updateChain->context==&owners[0] && expected.drawChain->context==&owners[0]);
        assert(expected.updateChain->callback==RuntimeSessionUpdateCallback && expected.drawChain->callback==RuntimeSessionDrawCallback);
        assert(expected.updateChain->flags==0xa5a5a5a7u && expected.drawChain->flags==0xa5a5a5a7u);
        assert(manager.updateHead.link.next==&expected.updateChain->link && manager.drawHead.link.next==&expected.drawChain->link);
    }
    if(copied){memcpy(expected.snapshot,M().snapshot,sizeof(expected.snapshot));expected.assetWord=reinterpret_cast<unsigned int>(assetRows[0][0]);}
    if(timer){if(!(expected.time.flags&1)){expected.time.flags|=1;expected.time.scale=&g_AnimationTimeScale;}expected.time.previous=-1;expected.time.current=0;expected.time.fraction=0;}
    assert(!memcmp(&owners[0],&expected,sizeof(expected)));
}
void Success(bool fresh,unsigned int flags,int stage=2,bool initialized=false,bool sound=false)
{
    Reset(fresh,flags,0,initialized);g_StageVariant=stage;waitSound=sound;lateTransition=sound;
    if(sound)g_SoundManagerQueue.commands[0].opcode=4;
    assert(Run()==0);SettingsExpected(fresh,stage==7?4:0,stage,flags);wantedSettings.value78=0;
    if(sound)wantedSettings.transition80=0;
    assert(!memcmp(&S(),&wantedSettings,sizeof(S())));
    if(fresh && stage!=7)assert(S().value38==1677721600 && S().valueb0==1677721700);
    assert(g_StageResourceFlags==(flags&~(fresh?0xfu:0xbu)) && g_AnimationTimeScale==1);
    assert(g_EndingAuxiliary==0 && !g_SessionTransitionValue0 && !g_SessionTransitionValue1);
    assert(W().active==0 && W().stopRequested==1 && LoadingState()==0 && !g_RuntimeLoadingGate);
    assert(pauseState.elapsed==0 && pauseState.limit==0);CheckOwner(true,true,true,true);
    assert(sleeps[1]==(fresh?0:1) && sleeps[2]==(sound?2:0));
    for(int c=0;c<7;++c)assert(workspace->records[c].count==beforeCounts[c]+(fresh && !c?1:0));
    CheckCommon();
}
void FactoryFailures()
{
    const int factories[]={References,Replay,Stage,Host,Files,Pool,Laser,ReplayOwner,Popups,Owner4534,Master,Owner43d4,Owner43c4,Distortion};
    for(unsigned int f=0;f<sizeof(factories)/sizeof(*factories);++f)
    {
        Reset();failService=factories[f];assert(Run()==-1);bool chains=failService!=References;
        CheckOwner(false,chains,false,chains);assert(allocationCount==(chains?2:0));
        assert(W().active==0 && W().stopRequested==1 && LoadingState()==2 && !g_RuntimeLoadingGate);
        assert(g_EndingAuxiliary==81 && g_SessionTransitionValue0==82 && g_SessionTransitionValue1==83);
        assert(!memcmp(&pauseState,&beforePause,sizeof(pauseState)) && events[eventCount-1]==Signal2);
        int at=-1;for(int i=0;i<eventCount;++i)if(events[i]==failService){assert(at==-1);at=i;}
        assert(at>=0);for(int i=at+1;i<eventCount;++i)assert(events[i]==Signal2);
        CheckCommon();
    }
}
void WaitAndNotification(bool abort)
{
    Reset(false,2);waitRenderer=true;abortWait=abort;rendererWords[0]=0;mutateNotify=true;
    int result=Run();assert(result==(abort?-1:0));
    assert(sleeps[0]==(abort?1:2));
    if(abort)
    {CheckOwner(false,false,false,false);assert(!allocationCount && eventCount==3 && events[0]==Signal2);assert(animations[0].event==-3 && g_AnimationTimeScale==0.25f);}
    else {CheckOwner(true,true,true,true);assert(animations[0].event==2 && animations[1].event==-5 && M().animation==&animations[1]);}
    CheckCommon();
}
void Mutation()
{
    Reset(true,0);mutateBombs=mutateReferences=mutateRefresh=mutateFactories=mutateNotify=true;
    assert(Run()==0);
    assert(g_SecondaryDialogueSession==reinterpret_cast<SecondaryDialogueSessionView *>(&owners[1]));
    assert(S().highScore==1000 && S().highScoreContinueCount==-5 && S().valueb0==-1700 && S().value38==-1700);
    assert(S().power==100 && S().adjustment==-512 && !S().extendIndex);
    assert(workspace->records[5].count==beforeCounts[5]+1 && workspace->records[0].count==beforeCounts[0]);
    assert(owners[0].assetWord==reinterpret_cast<unsigned int>(assetRows[0][0]));
    assert(g_SessionHostAssetTable==assetRows[2] && g_StageResourceFlags==0);
    CheckOwner(true,true,true,true);CheckCommon();
}
void Throwing(int event,int allocation=0)
{
    Reset(false,0);throwService=event;failAllocation=allocation;Snapshot();tracking=true;bool caught=false;
    try{StartRuntimeSession();}catch(int code){assert(code==(allocation?51:52));caught=true;}tracking=false;assert(caught);
    assert((owners[0].flags&0xcu)==4 && W().active==8 && W().stopRequested==4 && LoadingState()==1);
    assert(g_EndingAuxiliary==81 && g_SessionTransitionValue0==82 && g_SessionTransitionValue1==83);
    assert(allocationCount==(allocation?allocation-1:event==Execute?0:event==UpdateRegister?1:2));
    if(event==UpdateRegister || allocation==1)assert(owners[0].updateChain==&oldChains[0]);
    if(event==DrawRegister || allocation==2){assert(owners[0].updateChain==allocated[0]);assert(owners[0].drawChain==&oldChains[1]);}
    CheckCommon();
}
void AdditionalBranches()
{
    Reset(false,0);flipOn60=true;assert(Run()==0);SettingsExpected(true,0,2,0);wantedSettings.value78=0;
    assert(!memcmp(&S(),&wantedSettings,sizeof(S())) && sleeps[1]==1 && workspace->records[0].count==beforeCounts[0]+1);
    CheckOwner(true,true,true,true);CheckCommon();
    const unsigned int counts[]={99998,99999,0xffffffffu};
    for(int i=0;i<3;++i)
    {
        Reset();workspace->records[0].count=counts[i];assert(Run()==0);
        assert(workspace->records[0].count==(i==0?99999u:i==1?99999u:0u));CheckCommon();
    }
    for(int positive=0;positive<2;++positive)
    {
        Reset(false,0);S().score=positive?101:-1;S().highScore=positive?-20:0;
        assert(Run()==0 && S().score==(positive?101:-1) && S().highScore==(positive?101:0));CheckCommon();
    }
    Reset(true,0,1);assert(Run()==0 && workspace->records[0].count==beforeCounts[0]);CheckCommon();
    Reset(true,0x10);S().livesSetting=5;S().powerLimit=100;S().step=300;
    assert(Run()==0 && S().lives==4 && S().power==100);CheckCommon();
    Reset();g_StageVariant=1;S().powerLimit=-1;S().step=-10;
    assert(Run()==0 && S().power==-1);CheckCommon();
    Reset();reuseAfterRefresh=true;assert(Run()==0);bool seenReuse=false,seenReplay=false;
    for(int j=0;j<eventCount;++j){if(events[j]==Reuse)seenReuse=true;if(events[j]==Replay)seenReplay=true;}
    assert(seenReuse && !seenReplay);CheckCommon();
    Reset();reuseAfterRefresh=true;failService=Stage;assert(Run()==-1);
    seenReuse=false;seenReplay=false;bool seenLoad=false,seenStage=false;
    for(int j=0;j<eventCount;++j)
    {
        if(events[j]==Reuse)seenReuse=true;
        if(events[j]==LoadHost)seenLoad=true;
        if(events[j]==Stage)seenStage=true;
        if(events[j]==Replay)seenReplay=true;
    }
    assert(seenReuse && seenLoad && seenStage && !seenReplay);
    assert(g_StageResourceFlags==2 && LoadingState()==2 && W().active==0 && W().stopRequested==1);
    CheckOwner(false,true,false,true);CheckCommon();
    Reset();failService=References;replaceOnCancel=true;assert(Run()==-1);
    RuntimeSessionStartView expected=beforeOwner[0];expected.flags|=12;expected.updateChain=&replacementChain;
    assert(!memcmp(&owners[0],&expected,sizeof(expected)) && replacementChain.flags==0x402 && oldChains[0].flags==0x40 && oldChains[1].flags==0x82);
    CheckCommon();
    Reset(false,2);owners[0].updateChain=owners[0].drawChain=0;rendererWords[0]=0;waitRenderer=abortWait=true;
    assert(Run()==-1);CheckOwner(false,false,false,false);CheckCommon();
    Reset(false,0);throwSignal=true;Snapshot();tracking=true;bool caught=false;
    try{StartRuntimeSession();}catch(int code){assert(code==52);caught=true;}tracking=false;
    assert(caught && allocationCount==2 && (owners[0].flags&12)==4 && owners[0].updateChain->flags==0xa5a5a5a5u);
    assert(LoadingState()==1 && g_RuntimeLoadingGate==9 && W().active==8 && W().stopRequested==4);
    assert(pauseState.elapsed==0 && owners[0].time.current==0 && g_EndingAuxiliary==81 && g_SessionTransitionValue0==82);
    for(int k=0;k<3;++k)assert(g_RuntimeLoadingAnimations[k].value==31u+k);
    CheckCommon();
}

}

// Factories and callback-capable external services are observation boundaries.
int __fastcall RuntimeSessionUpdateCallback(void *){assert(false);throw 90;}
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    assert(vm==reinterpret_cast<AnimationVmView *>(mutateNotify?&animations[1]:&animations[0]));
    assert(animations[0].event==2);Service(Execute);return -7;
}
void __stdcall UpdateSessionHostBombs(void *host,int bombs,int fragments)
{assert(host==g_SessionOwner43e4 && bombs==2 && fragments==3);Service(Bombs);if(mutateBombs)g_SecondaryActorDifficulty=1;}
SessionReferencesLifetimePrefixView *CreateSessionReferences()
{
    if(!Service(References))return 0;
    if(mutateReferences){g_StageVariant=7;S().powerLimit=400;S().step=100;}
    return reinterpret_cast<SessionReferencesLifetimePrefixView *>(0x78900000);
}
void __stdcall RefreshSecondaryReferenceEmitters(SecondaryActorReferencesView *self)
{
    assert(self==g_SecondaryActorReferences);Service(Refresh);
    if(mutateRefresh){g_StageResourceFlags|=8;g_SessionHostPrimarySelection=2;g_SessionHostSecondarySelection=1;}
    if(reuseAfterRefresh)g_StageResourceFlags|=2;
}
ReplaySessionView *__stdcall CreateReplaySession(int mode)
{assert(mode==owners[0].mode);return static_cast<ReplaySessionView *>(Factory(Replay));}
StageSceneStorageView *__stdcall CreateStageSceneStorage(const char *name)
{assert(name==g_SessionHostAssetTable[1]);return static_cast<StageSceneStorageView *>(Factory(Stage));}
SessionHostStorageView *CreateSessionHost(){return static_cast<SessionHostStorageView *>(Factory(Host));}
SessionActorFilesStorageView *CreateSessionActorFiles(){return static_cast<SessionActorFilesStorageView *>(Factory(Files));}
SessionRetainedPoolStorageView *CreateSessionRetainedPool(){return static_cast<SessionRetainedPoolStorageView *>(Factory(Pool));}
SessionListOwner44f4View *CreateSessionOwner44f4(){return static_cast<SessionListOwner44f4View *>(Factory(Laser));}
SessionReplayOwnerView *CreateSessionReplayOwner(){return static_cast<SessionReplayOwnerView *>(Factory(ReplayOwner));}
ActorPopupDrawingOwner *CreateActorInstructionPopups(){return static_cast<ActorPopupDrawingOwner *>(Factory(Popups));}
SessionThreeChainOwner4534View *CreateSessionOwner4534(){return static_cast<SessionThreeChainOwner4534View *>(Factory(Owner4534));}
void __cdecl ReuseReplaySessionStage(){Service(Reuse);}
int __stdcall LoadSessionHostState(SessionHostStorageView *host){assert(host==g_SessionOwner43e4);Service(LoadHost);return -1;}
SecondaryMasterView *__stdcall CreateSecondaryMaster(const char *filename)
{assert(filename==g_SessionHostAssetTable[3]);return static_cast<SecondaryMasterView *>(Factory(Master));}
int __cdecl ResetSecondaryMasterSchedule(){Service(ResetMaster);return -7;}
SessionFileOwner43d4View *CreateSessionOwner43d4(){return static_cast<SessionFileOwner43d4View *>(Factory(Owner43d4));}
SessionVmOwner43c4View *CreateSessionOwner43c4(){return static_cast<SessionVmOwner43c4View *>(Factory(Owner43c4));}
StageDistortionGateView *CreateSessionDistortionGate(){return static_cast<StageDistortionGateView *>(Factory(Distortion));}
int __cdecl QueueSessionDummyMusic(){Service(Dummy);if(mutateFactories)g_SessionHostAssetTable=assetRows[1];return -1;}
int __stdcall QueueMusicWaveRequest(int selection,const char *filename)
{assert(filename==g_SessionHostAssetTable[selection+4]);Service(selection?Wave1:Wave0);if(mutateFactories && !selection)g_SessionHostAssetTable=assetRows[2];return -1;}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id,short event)
{
    assert(id.value>=31 && id.value<=33);Push(event==1?Signal1:Signal2);
    assert((owners[0].flags&4u) && W().active==8);
    if(event==1){assert(owners[0].time.current==0 && owners[0].time.previous==-1);if(throwSignal)throw 52;}
    else if(replaceOnCancel){g_SecondaryDialogueSession=reinterpret_cast<SecondaryDialogueSessionView *>(&owners[1]);owners[0].updateChain=&replacementChain;}
}
int __stdcall AddToUpdateChain(ChainElement *element,int priority)
{
    assert(priority==10 && element->context==&owners[0] && owners[0].updateChain==&oldChains[0]);Service(UpdateRegister);
    int result=RealAddToUpdateChain(element,priority);assert(!result && owners[0].updateChain==&oldChains[0]);return 97;
}
int __stdcall AddToDrawChain(ChainElement *element,int priority)
{
    assert(priority==57 && element->context==&owners[0] && owners[0].updateChain==allocated[0] && owners[0].drawChain==&oldChains[1]);Service(DrawRegister);
    int result=RealAddToDrawChain(element,priority);assert(!result && owners[0].drawChain==&oldChains[1]);return -99;
}
extern "C" void WINAPI FixtureSleep(DWORD delay)
{
    if(delay==1)
    {
        ++sleeps[0];assert(waitRenderer && sleeps[0]<=2);
        if(abortWait)g_MainRuntime.flags|=0x100;
        else if(sleeps[0]==2){g_RenderBatch=reinterpret_cast<RenderBatchView *>(&rendererWords[1]);rendererWords[1]=-1;}
    }
    else if(delay==60){++sleeps[1];if(flipOn60)M().newSession=0x100;}
    else {assert(delay==16 && waitSound);++sleeps[2];if(sleeps[2]==2){g_SoundManagerQueue.commands[0].opcode=0;S().transition80=77;S().value78=lateTransition?1:0;}}
}
void *operator new(size_t size)
{
    if(tracking){assert(size==0x24);++allocationCalls;if(allocationCalls==failAllocation)throw 51;}
    void *p=malloc(size);if(!p)throw std::bad_alloc();memset(p,0xa5,size);
    if(tracking){assert(allocationCount<2);allocated[allocationCount++]=p;assert(S().time.previous==-1 && S().time.current==0);}
    return p;
}
void operator delete(void *p){free(p);}
int main()
{
    _set_error_mode(_OUT_TO_STDERR);_set_abort_behavior(0,_CALL_REPORTFAULT);
    assert(reinterpret_cast<void *>(&g_MainRuntime)==&RuntimeStartMainStorage && reinterpret_cast<void *>(&g_SessionSettings)==&RuntimeStartSettingsStorage);
    workspace=static_cast<ScoreRecordingWorkspaceView *>(malloc(sizeof(*workspace)));assert(workspace);
    Success(true,0);Success(false,0);Success(true,8);Success(true,2);Success(false,2);Success(true,1);
    Success(true,0x30,7,true);Success(true,0x10,1);Success(true,0x10,static_cast<unsigned int>(-1));Success(false,0,2,true,true);
    FactoryFailures();WaitAndNotification(false);WaitAndNotification(true);Mutation();AdditionalBranches();Success(false,4);
    Throwing(Execute);Throwing(UpdateRegister);Throwing(DrawRegister);Throwing(Host);Throwing(Wave0);Throwing(0,1);Throwing(0,2);
    tracking=false;for(int i=0;i<allocationCount;++i)free(allocated[i]);free(workspace);
    printf("Runtime session start protocols passed (%d cases)\n",cases);return 0;
}
