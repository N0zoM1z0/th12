#pragma once
#include "Chain.hpp"
#include "SceneAnimationVm.hpp"
#include "ReplaySessionLifetime.hpp"

// Repeated D8h state partition follows two identical native initialization
// sequences. Names and the original nominal member type remain unknown.
struct SessionReplaySlotStateView
{
    unsigned int unknown000, unknown004, unknown008;
    unsigned char unknown00c[0x80];
    unsigned int unknown08c;
    unsigned char unknown090[0x40];
    unsigned int unknown0d0, unknown0d4;
    SessionReplaySlotStateView()
    {
        unknown08c = 0; unknown000 = 0; unknown0d4 = 0;
        unknown0d0 = 1; unknown008 = 999;
    }
};
// Complete 2E0h allocation follows 431FB0. All 25 raw replay slots are owned;
// cleanup intentionally leaves their pointer words untouched after deletion.
struct SessionReplayOwnerView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    SceneVmTimer firstTime, secondTime;
    SessionReplaySlotStateView firstState, secondState;
    unsigned char unknown1e8[0x1c];
    ReplaySessionView *replays[25];
    unsigned char unknown268[0x78];
    SessionReplayOwnerView();
    void OpenPauseMenu();
    void RestorePausedSession();
    int UpdateReplayMenu();
};
typedef char SessionReplayOwnerLayout[(sizeof(SessionReplaySlotStateView)==0xd8 &&
    sizeof(SessionReplayOwnerView)==0x2e0 &&
    offsetof(SessionReplayOwnerView,firstState)==0x38 &&
    offsetof(SessionReplayOwnerView,secondState)==0x110 &&
    offsetof(SessionReplayOwnerView,replays)==0x204) ? 1 : -1];
extern void *g_SessionOwner4510;
int __fastcall SessionReplayOwnerUpdateCallback(void *);
int __fastcall SessionReplayOwnerDrawCallback(void *);
int __stdcall InitializeSessionReplayOwner(SessionReplayOwnerView *);
void DestroySessionOwner4510(void *);
SessionReplayOwnerView *__cdecl CreateSessionReplayOwner();
