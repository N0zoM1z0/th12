#include "RuntimeSessionLifetime.hpp"
#include "EndingSceneLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "MainRuntime.hpp"
#include "SoundQueue.hpp"
#include <new>
#include <string.h>

extern const char g_RuntimeShutdownSoundText[];
namespace
{
__forceinline SessionMainRuntimePrefixView &Runtime()
{ return *reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime); }
__forceinline void RemoveSessionChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        if (g_MainRuntime.flags & 0x8000)
        {
            EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
            ++g_MainRuntime.criticalDepth[0];
        }
        UnregisterChainElement(manager, element);
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
            --g_MainRuntime.criticalDepth[0];
        }
    }
}
__forceinline void ResumeTaskChains(SessionTaskChainsPrefixView *task)
{
    if (task->updateChain) task->updateChain->flags &= ~2u;
    if (task->drawChain) task->drawChain->flags &= ~2u;
}
}

void __stdcall DestroyRuntimeSession(SecondaryDialogueSessionView *self)
{
    SaveReplayRecording();
    g_AnimationTimeScale = 1.0f;
    g_StageResourceFlags &= ~3u;
    g_SessionTransitionValue0 = 0;
    g_SessionTransitionValue1 = 0;
    int mode = Runtime().mode;
    if (mode == 10 || mode == 11)
    {
        ShowSessionTransitionOverlay(480.0f, 392.0f);
        if (g_NextStageVariant == g_StageVariant) g_StageResourceFlags |= 1;
        mode = Runtime().mode;
    }
    else if (mode == 12)
    {
        ShowSessionTransitionOverlay(480.0f, 392.0f);
        g_StageResourceFlags |= 2;
        mode = Runtime().mode;
    }
    else if (mode == 4 || mode == 16)
    {
        ShowSessionTransitionOverlay(480.0f, 392.0f);
        mode = Runtime().mode;
    }
    else if (mode == 14)
    {
        ShowSessionTransitionOverlay(480.0f, 392.0f);
        if (g_NextStageVariant != g_StageVariant)
        {
            g_SessionSettings.RegisterContinue();
            g_StageResourceFlags |= 8;
        }
        g_StageResourceFlags |= 1;
        mode = Runtime().mode;
    }
    if (!(g_StageResourceFlags & 2))
    {
        if (mode != 15 && mode != 16)
        {
            ReplaySessionView *replay = g_ReplaySession;
            if (replay) delete replay;
        }
        StageSceneStorageView *stage = reinterpret_cast<StageSceneStorageView *>(g_StagePrimary);
        if (stage) delete stage;
        stage = reinterpret_cast<StageSceneStorageView *>(g_StageSecondary);
        if (stage) delete stage;
        void *owner = g_SessionOwner4510;
        if (owner) { DestroySessionOwner4510(owner); operator delete(owner); }
        SessionHostStorageView *host = static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
        if (host) { host->~SessionHostStorageView(); operator delete(host); }
        SecondaryActorReferencesView *references = g_SecondaryActorReferences;
        if (references)
        {
            reinterpret_cast<SessionReferencesLifetimePrefixView *>(references)->~SessionReferencesLifetimePrefixView();
            operator delete(references);
        }
        SecondaryHostFilesView *files = g_SecondaryActorFiles;
        if (files)
        {
            reinterpret_cast<SessionActorFilesStorageView *>(files)->~SessionActorFilesStorageView();
            operator delete(files);
        }
        SessionRetainedPoolPrefixView *pool = g_SessionRetainedPool;
        if (pool)
        {
            reinterpret_cast<SessionRetainedPoolStorageView *>(pool)->~SessionRetainedPoolStorageView();
            operator delete(pool);
        }
        owner = g_SessionOwner44f4;
        if (owner) { DestroySessionOwner44f4(owner); operator delete(owner); }
        owner = g_SessionOwner4524;
        if (owner)
        {
            static_cast<SessionVmOwner4524PrefixView *>(owner)->~SessionVmOwner4524PrefixView();
            operator delete(owner);
        }
        owner = g_SessionOwner4534;
        if (owner) { DestroySessionOwner4534(owner); operator delete(owner); }
    }
    else
    {
        PrepareSessionRetention();
        StageSceneStorageView *stage = reinterpret_cast<StageSceneStorageView *>(g_StageSecondary);
        if (stage) delete stage;
        g_StageSecondary = g_StagePrimary;
        ResumeTaskChains(static_cast<SessionTaskChainsPrefixView *>(g_SessionOwner4510));
        ResumeTaskChains(reinterpret_cast<SessionTaskChainsPrefixView *>(g_SecondaryActorFiles));
        ReplaySessionView *replay = g_ReplaySession;
        if (replay->auxiliaryChain) replay->auxiliaryChain->flags &= ~2u;
        if (replay->drawChain) replay->drawChain->flags &= ~2u;
        SessionRetainedPoolPrefixView *pool = g_SessionRetainedPool;
        memset(pool->records, 0, sizeof(pool->records));
        pool->count = 0;
        pool->cursor = 0;
    }
    if (!(g_StageResourceFlags & 9))
    {
        SecondaryMasterView *master = g_SecondaryMaster;
        if (master) { DestroySecondaryMaster(master); operator delete(master); }
    }
    else PrepareSecondaryMasterDestruction(g_SecondaryMaster);
    void *owner = g_SessionOwner43d4;
    if (owner) { DestroySessionOwner43d4(owner); operator delete(owner); }
    owner = g_SessionOwner43c4;
    if (owner)
    {
        static_cast<SessionVmOwner43c4View *>(owner)->~SessionVmOwner43c4View();
        operator delete(owner);
    }
    StageDistortionGateView *gate = g_StageDistortionGate;
    if (gate) { DestroySessionDistortionGate(gate); operator delete(gate); }
    RemoveSessionChain(self->updateChain);
    RemoveSessionChain(self->drawChain);
    g_SecondaryDialogueSession = 0;
    if (!(g_StageResourceFlags & 0x22))
        EnqueueSoundCommand(&g_SoundManagerQueue,
            (Runtime().settings & 0x10) ? 4 : 3, 0, g_RuntimeShutdownSoundText);
    StopSessionSoundEffects();
    Runtime().clearColor = (g_StageResourceFlags & 1) ? 0 : 0xff000000u;
    g_EndingAuxiliary = 1;
}
