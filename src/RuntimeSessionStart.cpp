#include "RuntimeSessionStart.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "SessionStartupServices.hpp"
#include "ReplayStartup.hpp"
#include "ReplayStageReuse.hpp"
#include "SessionReferencesInitialization.hpp"
#include "ReferenceEmitterRefresh.hpp"
#include "ScoreRecordingWorkspace.hpp"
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
#include "ScriptViewerUpdate.hpp"
#include "StageTween.hpp"
#include "PauseRecordRelease.hpp"
#include "MusicWaveRequest.hpp"
#include "SoundQueue.hpp"
#include "ChainRegistration.hpp"
#include <new>
#include <string.h>

namespace
{
#pragma pack(push,4)
struct RuntimeSessionStartScoreRowView
{
    unsigned char unknown000[0x18];
    unsigned int score;
    unsigned char stage;
    signed char rank;
};
#pragma pack(pop)
typedef char RuntimeSessionStartScoreRowLayout[(
    offsetof(RuntimeSessionStartScoreRowView, score)==0x18 &&
    offsetof(RuntimeSessionStartScoreRowView, rank)==0x1d)?1:-1];

struct SessionStartChainElement : ChainElement
{
    SessionStartChainElement()
    {
        flags&=~1u;callback=0;unknown0c=0;auxiliaryCallback=0;
        priority=0;link.element=this;link.next=0;link.previous=0;
    }
};
__forceinline ChainElement *MakeStartChain(ChainCallback callback,void *context)
{
    ChainElement *element=new SessionStartChainElement;
    element->SetCallback(callback);element->context=context;
    element->flags=(element->flags&~2u)|1u;
    return element;
}
__forceinline RuntimeSessionStartMainView &Main()
{return *reinterpret_cast<RuntimeSessionStartMainView *>(&g_MainRuntime);}
__forceinline void __fastcall NotifySessionAnimation(AnimationEventVmView *animation, int event)
{
    AnimationVmEventCallback callback = animation->callback;
    if (callback) callback(animation, event);
    animation->event = static_cast<short>(event);
}
__forceinline RuntimeSessionStartSettingsView &Settings()
{return *reinterpret_cast<RuntimeSessionStartSettingsView *>(&g_SessionSettings);}
__forceinline void SetStartPower(int value)
{
    Settings().power=value;
    if(Settings().power>Settings().powerLimit)Settings().power=Settings().powerLimit;
    else if(Settings().power<Settings().step)Settings().power=Settings().step;
}
__forceinline StoredCharacterRecordView &CharacterRecord()
{
    const int primary = g_SessionHostPrimarySelection;
    const int secondary = g_SessionHostSecondarySelection;
    return reinterpret_cast<ScoreRecordingWorkspaceView *>(g_ReplayRecordingWorkspace)->
        records[secondary+primary*2];
}
__forceinline void FinishWorker()
{
    RuntimeWorkerView &worker=reinterpret_cast<RuntimeSessionWorkerFieldsView *>(&g_MainRuntime)->worker;
    worker.active=0;worker.stopRequested=1;
}
}

int __cdecl StartRuntimeSession()
{
    RuntimeSessionStartView *self=
        reinterpret_cast<RuntimeSessionStartView *>(g_SecondaryDialogueSession);
    self->flags|=4u;
    while(*reinterpret_cast<int *>(g_RenderBatch)>=0)
    {
        if(g_MainRuntime.flags&0x180u)goto failed;
        Sleep(1);
    }
    {
        if(!Main().newSession)Sleep(60);
        const int event=2;
        NotifySessionAnimation(Main().animation, event);
        ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(Main().animation));
        g_AnimationTimeScale=1.0f;
        Settings().transition7c=0;Settings().transition80=0;
        if(Main().newSession)
        {
            int difficulty;
            if(g_StageVariant==7)
            {
                g_SecondaryActorDifficulty=4;
                difficulty=g_SecondaryActorDifficulty;
            }
            else difficulty=g_SecondaryActorDifficulty;
            const int characterIndex =
                g_SessionHostPrimarySelection * 2 + g_SessionHostSecondarySelection;
            const int characterOffset = characterIndex * sizeof(StoredCharacterRecordView);
            const int difficultyOffset = difficulty * sizeof(StoredScoreEntryView) * 10;
            RuntimeSessionStartScoreRowView *record =
                reinterpret_cast<RuntimeSessionStartScoreRowView *>(
                    reinterpret_cast<unsigned char *>(g_ReplayRecordingWorkspace) +
                    characterOffset + difficultyOffset);
            // Keep the flag test before the score loads and the clear after them.
            if(g_StageResourceFlags&8u)
            {
                Settings().highScore = static_cast<int>(record->score);
                Settings().highScoreContinueCount = record->rank;
            }
            else
            {
                Settings().highScore = static_cast<int>(record->score);
                Settings().highScoreContinueCount = record->rank;
                Settings().continueCount=0;
            }
            Settings().value9c=0;Settings().score=0;Settings().bombs=event;
            if(g_SessionOwner43e4)
                UpdateSessionHostBombs(g_SessionOwner43e4,event,Settings().bombFragments);
            Settings().valueb0=static_cast<int>(static_cast<unsigned int>(g_SessionStartupValueB0[g_SecondaryActorDifficulty])*100u);
            int valueb4=static_cast<int>(static_cast<unsigned int>(g_SessionStartupValueB4[g_SecondaryActorDifficulty])*100u);
            double scaled=Settings().valueb0/100.0;
            float divided=static_cast<float>(scaled);
            Settings().bombFragments=0;
            Settings().values.values[2]=0;Settings().values.values[1]=0;Settings().values.values[0]=0;
            Settings().values.count=0;Settings().values.phase=0;
            Settings().valueb4=valueb4;
            Settings().value38=static_cast<int>(divided*100.0);
            Settings().lifeFragments=0;
            if(!(g_StageResourceFlags&0x10u))Settings().lives=event;
            else if(Settings().livesSetting==0)Settings().lives=9;
            else Settings().lives=static_cast<int>(
                static_cast<unsigned int>(Settings().livesSetting)-1u);
            if(!CreateSessionReferences())goto failed;
            if(static_cast<int>(g_StageVariant)<=1 || g_StageVariant==7)SetStartPower(0);
            else if(!(g_StageResourceFlags&8u))SetStartPower(200);
            else SetStartPower(400);
            RefreshSecondaryReferenceEmitters(g_SecondaryActorReferences);
            g_StageResourceFlags&=~4u;
            if(!self->mode)
            {
                if(static_cast<int>(CharacterRecord().count)<99999)++CharacterRecord().count;
            }
            const unsigned char resourceFlags =
                *reinterpret_cast<const volatile unsigned char *>(&g_StageResourceFlags);
            Settings().extendIndex=0;
            Settings().adjustment=(resourceFlags&8u)?-512:0;
        }
        else if(Settings().score>Settings().highScore)Settings().highScore=Settings().score;

        Settings().time.SetFrame(-1);
        ChainElement *element=MakeStartChain(RuntimeSessionUpdateCallback,self);
        AddToUpdateChain(element,10);self->updateChain=element;
        element=MakeStartChain(RuntimeSessionDrawCallback,self);
        AddToDrawChain(element,57);self->drawChain=element;
        memcpy(self->snapshot,Main().snapshot,sizeof(self->snapshot));
        const char **assetTable =
            *reinterpret_cast<const char **volatile *>(&g_SessionHostAssetTable);
        self->assetWord=reinterpret_cast<unsigned int>(assetTable[0]);
        void *branchResult;
        if(!(g_StageResourceFlags&2u))
        {
            if(!CreateReplaySession(self->mode) ||
               !CreateStageSceneStorage(g_SessionHostAssetTable[1]) ||
               !CreateSessionHost() || !CreateSessionActorFiles() ||
               !CreateSessionRetainedPool() || !CreateSessionOwner44f4() ||
               !CreateSessionReplayOwner() || !CreateActorInstructionPopups())goto failed;
            branchResult=CreateSessionOwner4534();
        }
        else
        {
            ReuseReplaySessionStage();
            LoadSessionHostState(static_cast<SessionHostStorageView *>(g_SessionOwner43e4));
            branchResult=CreateStageSceneStorage(g_SessionHostAssetTable[1]);
        }
        if(!branchResult)goto failed;
        if(!(g_StageResourceFlags&9u))
        {if(!CreateSecondaryMaster(g_SessionHostAssetTable[3]))goto failed;}
        else ResetSecondaryMasterSchedule();
        if(!CreateSessionOwner43d4() || !CreateSessionOwner43c4() ||
           !CreateSessionDistortionGate())goto failed;
        if(!(g_StageResourceFlags&0x20u))
        {
            QueueSessionDummyMusic();
            QueueMusicWaveRequest(0,g_SessionHostAssetTable[4]);
            QueueMusicWaveRequest(1,g_SessionHostAssetTable[5]);
        }
        reinterpret_cast<RuntimeSessionStartPauseView *>(g_PauseRecordTiming)->limit=0.0;
        reinterpret_cast<RuntimeSessionStartPauseView *>(g_PauseRecordTiming)->elapsed=0.0;
        SetStageTimer(&self->time,0);
        while(g_SoundManagerQueue.commands[0].opcode)Sleep(16);
        if(Settings().value78)Settings().transition80=0;
        Settings().value78=0;
        reinterpret_cast<RuntimeLoadingPresentationView *>(&g_MainRuntime)->Finish();
        self->flags&=~4u;g_StageResourceFlags&=~0xbu;
        FinishWorker();
        g_EndingAuxiliary=0;g_SessionTransitionValue0=0;g_SessionTransitionValue1=0;
        SuspendScriptViewerOwner(reinterpret_cast<SessionTaskChainsPrefixView *>(self));
        return 0;
    }
failed:
    self->flags|=8u;
    reinterpret_cast<RuntimeLoadingPresentationView *>(&g_MainRuntime)->Cancel();
    FinishWorker();
    if(self->updateChain)self->updateChain->flags|=2u;
    if(self->drawChain)self->drawChain->flags|=2u;
    return -1;
}
