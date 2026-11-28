#pragma once
#include "SceneAnimationVm.hpp"
#include "RenderBatch.hpp"
#include "SecondaryDamageAreas.hpp"

struct SecondaryRibbonInput
{
    float x, y, angle;
    CameraVector reference;
};
struct SecondaryRibbonVertex
{
    CameraVector position;
    float rhw;
    unsigned int color;
    float u, v;
};
struct SecondaryRibbonEffectView
{
    SecondaryRibbonVertex vertices[24];
    CameraVector history[12];
    SecondaryMotionView motion;
    unsigned char unknown364[0x90];
    StageTimerView time;
    CameraVector reference;
    SecondaryDamageAreaView *area;
};
typedef char SecondaryRibbonInputLayout[(sizeof(SecondaryRibbonInput) == 24 &&
    offsetof(SecondaryRibbonInput, reference) == 12) ? 1 : -1];
typedef char SecondaryRibbonVertexLayout[(sizeof(SecondaryRibbonVertex) == sizeof(RenderVertex) &&
    offsetof(SecondaryRibbonVertex, color) == offsetof(RenderVertex, color) &&
    offsetof(SecondaryRibbonVertex, u) == offsetof(RenderVertex, u)) ? 1 : -1];
typedef char SecondaryRibbonEffectLayout[(sizeof(SecondaryRibbonEffectView) == 0x418 &&
    offsetof(SecondaryRibbonEffectView, history) == 0x2a0 &&
    offsetof(SecondaryRibbonEffectView, motion) == 0x330 &&
    offsetof(SecondaryRibbonEffectView, time) == 0x3f4 &&
    offsetof(SecondaryRibbonEffectView, reference) == 0x408 &&
    offsetof(SecondaryRibbonEffectView, area) == 0x414) ? 1 : -1];

int __fastcall InitializeSecondaryRibbonEffect(SceneAnimationVmView *vm,
    const SecondaryRibbonInput *input);
int __fastcall UpdateSecondaryRibbonEffect(SceneAnimationVmView *vm);
