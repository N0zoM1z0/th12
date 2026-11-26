#pragma once
#include "Chain.hpp"
#include "StageSceneLifecycle.hpp"
#include "StageSceneObjects.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryActorLifetime.hpp"
#include "ReplaySessionLifetime.hpp"
#include "GameplaySceneLifetime.hpp"
#include <stddef.h>

// Complete 78h allocation follows 422700; original nominal class is unknown.
struct SecondaryDialogueSessionView
{
    unsigned int flags, unknown004;
    ChainElement *updateChain, *drawChain;
    unsigned char unknown010[0x68];
};
struct SessionTaskChainsPrefixView
{
    unsigned char unknown000[8];
    ChainElement *updateChain, *drawChain;
};
// Only the range cleared by 422290 and the two following counters are named.
struct SessionRetainedPoolPrefixView
{
    unsigned char unknown000[0x14];
    unsigned char records[0x666fc0];
    unsigned int unknown666fd4, count, unknown666fdc, cursor;
};
// A projection of existing game-setting storage, not another storage definition.
struct SessionSettingsPrefixView
{
    unsigned char unknown000[0x84];
    int continueCount;
    void RegisterContinue();
};
struct SessionMainRuntimePrefixView
{
    unsigned char unknown000[0x200];
    unsigned int settings;
    unsigned char unknown204[0x558 - 0x204];
    int mode;
    unsigned char unknown55c[0x9c0 - 0x55c];
    unsigned int clearColor;
};
typedef char RuntimeSessionLayout[(sizeof(SecondaryDialogueSessionView)==0x78 &&
    offsetof(SecondaryDialogueSessionView,updateChain)==8 &&
    offsetof(SessionSettingsPrefixView,continueCount)==0x84 &&
    offsetof(SessionMainRuntimePrefixView,mode)==0x558 &&
    offsetof(SessionMainRuntimePrefixView,clearColor)==0x9c0 &&
    offsetof(SessionRetainedPoolPrefixView,count)==0x666fd8 &&
    offsetof(SessionRetainedPoolPrefixView,cursor)==0x666fe0) ? 1 : -1];

extern SecondaryDialogueSessionView *g_SecondaryDialogueSession;
extern SessionSettingsPrefixView g_SessionSettings;
extern unsigned int g_SessionTransitionValue0, g_SessionTransitionValue1;
extern unsigned int g_NextStageVariant;
extern void *g_SessionOwner4510, *g_SessionOwner43e4, *g_SessionOwner44f4;
extern void *g_SessionOwner4524, *g_SessionOwner4534, *g_SessionOwner43d4, *g_SessionOwner43c4;
extern SessionRetainedPoolPrefixView *g_SessionRetainedPool;

// Ordinary logical declarations. Native private EAX/EBX calls remain a codegen
// frontier until these owner bodies supply their actual compiler context.
void DestroySessionOwner4510(void *);
void __stdcall DestroySessionOwner43e4(void *);
void __stdcall DestroySessionReferences(SecondaryActorReferencesView *);
void __stdcall DestroySessionActorFiles(SecondaryHostFilesView *);
void __stdcall DestroySessionRetainedPool(SessionRetainedPoolPrefixView *);
void DestroySessionOwner44f4(void *);
void __stdcall DestroySessionOwner4524(void *);
void DestroySessionOwner4534(void *);
void __cdecl PrepareSessionRetention();
void DestroySessionOwner43d4(void *);
void __stdcall DestroySessionOwner43c4(void *);
void DestroySessionDistortionGate(StageDistortionGateView *);

void __stdcall ShowSessionTransitionOverlay(float x, float y);
void __cdecl StopSessionSoundEffects();
void __stdcall DestroyRuntimeSession(SecondaryDialogueSessionView *);
