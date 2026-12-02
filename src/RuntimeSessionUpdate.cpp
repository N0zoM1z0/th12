#include "RuntimeSessionUpdate.hpp"
#include "ScriptViewerUpdate.hpp"
#include "SessionReferencesReset.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "SecondaryActorFactory.hpp"
#include "StageSceneControl.hpp"
#include "RuntimeSceneOwners.hpp"
#include "SceneTransitionCreation.hpp"
#include "AsciiSceneLifetime.hpp"
#include "InputBackend.hpp"
#include "StageTween.hpp"
#include <new>
#include <string.h>

void __cdecl ResetSessionHostTimedAnimations();
void __cdecl ResetSessionRetainedPool();
void __cdecl PauseSecondaryMasterChains();
void __cdecl PauseSessionOwner4510Chains();
void __cdecl PauseSessionDistortionGateChains();
void __cdecl PauseSessionOwner4534Chains();
void __cdecl ReleaseAsciiTransition();
int __cdecl QueueSessionDummyMusic();
int __stdcall PlaySessionMusic(int track,int index);

extern const char g_RuntimeSessionMainScript[]="main";

namespace
{
struct SessionUpdateSettings
{
    unsigned char unknown000[0x20];
    unsigned int frames;
    unsigned char unknown024[0x50-0x24];
    int primarySelection,secondarySelection;
};
struct SessionUpdateRuntime
{
    unsigned char unknown000[0x558];
    int mode;
    unsigned char unknown55c[0x7f0-0x55c];
    RuntimeWorkerView worker;
};
struct SessionUpdateReplay
{
    unsigned char unknown000[0x10];
    int mode;
};
struct SessionUpdateScoreRecord
{
    unsigned char unknown000[0x594];
    int frames;
    unsigned char unknown598[0x45f4-0x598];
};
struct SessionUpdateMusicIndex
{
    unsigned char unknown000[0x34];
    int index;
};
typedef char SessionUpdateFieldLayout[(
    offsetof(SessionUpdateSettings,frames)==0x20 &&
    offsetof(SessionUpdateSettings,primarySelection)==0x50 &&
    offsetof(SessionUpdateSettings,secondarySelection)==0x54 &&
    offsetof(SessionUpdateRuntime,mode)==0x558 &&
    offsetof(SessionUpdateRuntime,worker)==0x7f0 &&
    offsetof(SessionUpdateScoreRecord,frames)==0x594 &&
    offsetof(SessionUpdateMusicIndex,index)==0x34 &&
    sizeof(SessionUpdateScoreRecord)==0x45f4)?1:-1];

__forceinline SessionUpdateRuntime &Runtime()
{return *reinterpret_cast<SessionUpdateRuntime *>(&g_MainRuntime);}
__forceinline SessionTaskChainsPrefixView *Chains(void *owner)
{return reinterpret_cast<SessionTaskChainsPrefixView *>(owner);}
__forceinline void SuspendRequiredChains(void *owner)
{
    SessionTaskChainsPrefixView *chains=Chains(owner);
    chains->updateChain->flags|=2u;
    chains->drawChain->flags|=2u;
}
__forceinline void RestartAndSuspendSession()
{
    ResetSessionActorFiles();
    ResetScriptViewerReferences();
    ResetSessionRetainedPool();
    PrepareSecondaryMasterDestruction(g_SecondaryMaster);
    ClearSessionOwnedNodes();
    g_SessionTransitionValue0=0;
    g_SessionTransitionValue1=0;
    PrepareRuntimeSessionReplay();
    SecondaryActorCreationParameters parameters;
    memset(&parameters,0,sizeof(parameters));
    CreateSecondaryActor(g_RuntimeSessionMainScript,&parameters);
    SuspendScriptViewerHost();
    PauseSessionOwner4510Chains();
    SuspendScriptViewerReferences();
    SuspendScriptViewerOwner(Chains(g_SecondaryActorFiles));
    PauseSecondaryMasterChains();
    SuspendScriptViewerOwner(Chains(g_SessionRetainedPool));
    SuspendScriptViewerOwner(Chains(g_SessionOwner44f4));
    SuspendRequiredChains(g_SessionOwner43d4);
    SuspendScriptViewerOwner(Chains(g_SessionOwner43c4));
    SuspendRequiredChains(g_SessionOwner4524);
    PauseSessionDistortionGateChains();
    PauseSessionOwner4534Chains();
}
}

void __cdecl ClearSessionOwnedNodes()
{
    SessionOwnedNodeView *node=static_cast<SessionListOwner44f4PrefixView *>(g_SessionOwner44f4)->first;
    while(node)
    {
        void (__thiscall *release)(SessionOwnedNodeView *)=node->vtable->release;
        SessionOwnedNodeView *next=node->next;
        release(node);
        node->previous->next=node->next;
        if(node->next)node->next->previous=node->previous;
        operator delete(node);
        node=next;
    }
}

int RuntimeSessionUpdateView::Update()
{
    SessionHostStorageView *host=static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
    if((host->flags&0x200u) && host->time.current<120)return 1;
    if(time.current==0)
    {
        ResetSessionHostTimedAnimations();
        if(flags&8u)
        {
            Runtime().worker.Stop();
            Runtime().mode=(g_MainRuntime.flags&0x2000u)?2:3;
            return 1;
        }
        ActivateStageSceneStorage();
        if(g_StageSecondary)
        {
            BeginRetainedStageSceneTransition();
            BeginPrimaryStageSceneTransition();
            flags|=0x800u;
            SignalSecondaryAnimationEvent(AnimationVmId(
                static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->transitionIds[0]),1);
        }
        else
        {
            flags&=~0x800u;
            RestartAndSuspendSession();
            if(!(g_StageResourceFlags&0x20u))
                PlaySessionMusic(0,reinterpret_cast<SessionUpdateMusicIndex *>(g_ScriptViewer)->index);
            SignalSecondaryAnimationEvent(AnimationVmId(g_AsciiScene->unknown18fb8),1);
            ReleaseAsciiTransition();
        }
    }
    else if(time.current==30 && (flags&0x800u))
    {
        flags&=~0x800u;
        RestartAndSuspendSession();
        QueueSessionDummyMusic();
        PlaySessionMusic(0,reinterpret_cast<SessionUpdateMusicIndex *>(g_ScriptViewer)->index);
        ReleaseAsciiTransition();
        SetStageTimer(&time,0);
    }
    if(time.current==5)g_RuntimeSceneLoading=2;
    StageSceneStorageView *retained=reinterpret_cast<StageSceneStorageView *>(g_StageSecondary);
    if(retained && (retained->scriptFlags&8u))
    {
        if(retained)delete retained;
    }
    if(flags&4u)
    {
        flags|=0x80u;
        return 1;
    }
    Runtime().worker.Stop();
    if(g_StageResourceFlags&0x20u)
    {
        if((g_InputState.current&0x80103u) || (flags&0x70u))
            Runtime().mode=(g_MainRuntime.flags&0x2000u)?2:4;
        if(time.current==3540)CreateStageTransition(5,60,0,0,0,59);
        else if(time.current==3600)SetNextRuntimeMode(&g_MainRuntime,4);
    }
    UpdateRuntimeSessionScore();
    if(flags&0x10u)return 3;
    if(flags&0x20u)return 3;
    if(flags&0x40u)return 3;
    if(reinterpret_cast<SessionUpdateReplay *>(g_ReplaySession)->mode!=1)
    {
        SessionUpdateSettings &settings=*reinterpret_cast<SessionUpdateSettings *>(&g_SessionSettings);
        SessionUpdateScoreRecord *records=reinterpret_cast<SessionUpdateScoreRecord *>(g_ReplayRecordingWorkspace);
        int &frames=records[settings.secondarySelection+settings.primarySelection*2].frames;
        if(frames<0x0cdfe5ff)++frames;
    }
    ++g_SessionTransitionValue0;
    ++g_SessionTransitionValue1;
    ++reinterpret_cast<SessionUpdateSettings *>(&g_SessionSettings)->frames;
    AdvanceStageTimer(&time);
    return 1;
}

int __fastcall RuntimeSessionUpdateCallback(void *context)
{return static_cast<RuntimeSessionUpdateView *>(context)->Update();}
