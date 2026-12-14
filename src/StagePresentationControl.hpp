#pragma once
#include "StageSceneStorage.hpp"
#include "AnimationVmBindings.hpp"

// Presentation fields of the existing Stage allocation. The two retained
// animation ID slots are distinct from its embedded animation VMs.
struct StagePresentationControlView
{
    unsigned char unknown000[0x2770];
    unsigned int drawCount, tint;
    int accent;
    CameraVector accentFirst, accentSecond;
    unsigned char unknown2794[0x35f8 - 0x2794];
    unsigned int retainedAnimationIds[2];
};
typedef char StagePresentationControlLayout[(
    offsetof(StagePresentationControlView, accent) == 0x2778 &&
    offsetof(StagePresentationControlView, accentFirst) == 0x277c &&
    offsetof(StagePresentationControlView, accentSecond) == 0x2788 &&
    offsetof(StagePresentationControlView, retainedAnimationIds) == 0x35f8 &&
    sizeof(StagePresentationControlView) == 0x3600) ? 1 : -1];

void __stdcall SetStagePresentationAccentVectors(StageSceneStorageView *self,
    const CameraVector *first, const CameraVector *second);
void __stdcall BeginStagePresentationCount(StageSceneStorageView *self);
void __stdcall EndStagePresentationCount(StageSceneStorageView *self);
