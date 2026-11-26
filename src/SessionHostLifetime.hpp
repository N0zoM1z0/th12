#pragma once
#include "Chain.hpp"
#include "SceneAnimationVm.hpp"
#include "SessionRetention.hpp"

// Complete 6D50h allocation follows 41DF40. Nominal original type is unknown.
struct SessionHostStorageView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    SceneAnimationVmView primaryVms[8], secondaryVms[8], pairedVms[2], auxiliaryVms[4];
    unsigned int unknown6788;
    SceneAnimationVmView finalVm;
    unsigned int animationIds[10], transitionIds[2], unknown6c70, unknown6c74;
    unsigned int transitionId, resetWords[10], primaryId;
    unsigned char unknown6ca8[8];
    unsigned int secondaryId;
    unsigned char unknown6cb4[0x0c];
    SceneVmTimer transitionTime;
    ChainElement *overlayChain;
    unsigned char unknown6cd8[0x0c];
    AnimationFileView *retainedFile;
    unsigned char unknown6ce8[0x0c];
    unsigned int cleanupState;
    unsigned char unknown6cf8[0x20];
    unsigned int flags;
    SceneVmTimer time;
    SessionRetentionAnimationsPrefixView *animations;
    void *data;
    unsigned char unknown6d38[0x0c];
    AnimationDocumentView *attachedFile;
    unsigned char unknown6d48[8];
    SessionHostStorageView();
    ~SessionHostStorageView();
};
typedef char SessionHostLayout[(sizeof(SessionHostStorageView)==0x6d50 &&
    offsetof(SessionHostStorageView,primaryVms)==0x10 &&
    offsetof(SessionHostStorageView,secondaryVms)==0x25b0 &&
    offsetof(SessionHostStorageView,pairedVms)==0x4b50 &&
    offsetof(SessionHostStorageView,auxiliaryVms)==0x54b8 &&
    offsetof(SessionHostStorageView,finalVm)==0x678c &&
    offsetof(SessionHostStorageView,animationIds)==0x6c40 &&
    offsetof(SessionHostStorageView,overlayChain)==0x6cd4 &&
    offsetof(SessionHostStorageView,retainedFile)==0x6ce4 &&
    offsetof(SessionHostStorageView,animations)==0x6d30 &&
    offsetof(SessionHostStorageView,attachedFile)==0x6d44) ? 1 : -1];
extern void *g_SessionRetainedHostData;
extern const char g_SessionHostAnimationFilename[], g_SessionHostAnimationError[];
int __fastcall SessionHostUpdateCallback(void *);
int __fastcall SessionHostDrawCallback(void *);
int __fastcall SessionHostOverlayCallback(void *);
int __stdcall LoadSessionHostState(SessionHostStorageView *);
int __stdcall InitializeSessionHost(SessionHostStorageView *);
void __stdcall PrepareSessionHostDestruction(SessionHostStorageView *);
SessionHostStorageView *__cdecl CreateSessionHost();
void __cdecl ReleaseSessionHost();
