#pragma once
#include "ReplayPauseMenu.hpp"
#include "MenuSelection.hpp"

// Independent complete projection over the established 2E0h replay-menu owner.
struct ReplayPauseStateFieldsView
{
    unsigned int flags,mode;
    ChainElement *updateChain,*drawChain;
    StageTimerView firstTime,secondTime;
    MenuSelectionView first,second;
    AnimationVmId menuId,backgroundId;
    int nameLength,recordingCompleted;
    unsigned int unknown1f8;
    int endMenu;
    unsigned int savedLoading;
    ReplaySessionView *replays[25];
    unsigned char unknown268[0x2cc-0x268];
    char name[12];
    float savedTimeScale;
    void *animationFile;
};
typedef char ReplayPauseStateLayout[(
    sizeof(ReplayPauseStateFieldsView)==sizeof(SessionReplayOwnerView) &&
    offsetof(ReplayPauseStateFieldsView,first)==0x38 &&
    offsetof(ReplayPauseStateFieldsView,second)==0x110 &&
    offsetof(ReplayPauseStateFieldsView,menuId)==0x1e8 &&
    offsetof(ReplayPauseStateFieldsView,nameLength)==0x1f0 &&
    offsetof(ReplayPauseStateFieldsView,endMenu)==0x1fc &&
    offsetof(ReplayPauseStateFieldsView,replays)==0x204 &&
    offsetof(ReplayPauseStateFieldsView,name)==0x2cc &&
    offsetof(ReplayPauseStateFieldsView,savedTimeScale)==0x2d8)?1:-1];

extern const char g_ReplayMenuSlotFilename[],g_ReplayMenuDefaultName[],g_ReplayMenuCharacters[];
ReplaySessionView *__stdcall LoadReplayMenuSlot(const char *filename);
void __stdcall DeleteReplayMenuSlot(ReplaySessionView *replay);
// Native filename/name register inputs and one real stack flag; RET4.
int __fastcall SaveReplayMenuSlot(const char *filename,const char *name,int flag);
