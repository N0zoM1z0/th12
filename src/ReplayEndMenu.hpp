#pragma once
#include "SessionReplayOwnerLifetime.hpp"

struct ReplayEndMenuFieldsView
{
    unsigned char unknown000[0x1e8];
    AnimationVmId menuId,backgroundId;
    unsigned char unknown1f0[0x200-0x1f0];
    unsigned int savedLoading;
    unsigned char unknown204[0x2d8-0x204];
    float savedTimeScale;
    void *animationFile;
};
typedef char ReplayEndMenuLayout[(
    offsetof(ReplayEndMenuFieldsView,menuId)==0x1e8 &&
    offsetof(ReplayEndMenuFieldsView,backgroundId)==0x1ec &&
    offsetof(ReplayEndMenuFieldsView,savedLoading)==0x200 &&
    offsetof(ReplayEndMenuFieldsView,savedTimeScale)==0x2d8 &&
    offsetof(ReplayEndMenuFieldsView,animationFile)==0x2dc &&
    sizeof(ReplayEndMenuFieldsView)==sizeof(SessionReplayOwnerView))?1:-1];

AnimationVmId __stdcall CreateReplayMenuAnimation(void *file,int script);
void __stdcall PrepareReplayMenuAnimation(AnimationVmId id);
void __cdecl ShowReplayEndMenu();
extern const char g_ReplayEndMenuPauseCommand[];
