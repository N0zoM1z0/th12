#pragma once
#include "RenderBatch.hpp"
#include "CameraVector.hpp"
#include "AnimationTweenTypes.hpp"

struct AnimationVmDrawRendererView : RenderBatchView
{
    int DrawAnimationVm(AnimationVmView *vm, unsigned char flags);
};
extern RenderVertex g_AnimationQuad[4];

void __stdcall SetAnimationUv(AnimationFloatPair *output, const CameraVector *point);
unsigned int __stdcall ScaleAnimationColorChannel(unsigned char value, unsigned char scale);
float __stdcall FloorAnimationCoordinate(float value);
void __stdcall BuildAnimationVmQuad(AnimationVmView *vm, CameraVector *first,
    CameraVector *second, CameraVector *third, CameraVector *fourth);
void __stdcall BuildUnroundedAnimationVmQuad(AnimationVmView *vm, CameraVector *first,
    CameraVector *second, CameraVector *third, CameraVector *fourth);
void __stdcall ApplyAnimationVmDrawState(RenderBatchView *renderer, AnimationVmView *vm);
int __stdcall AppendRenderQuad(RenderBatchView *renderer, const RenderVertex *quad);
int __stdcall DrawUnrotatedAnimationVm(RenderBatchView *renderer, AnimationVmView *vm);
int __stdcall DrawUnroundedAnimationVm(RenderBatchView *renderer, AnimationVmView *vm);
