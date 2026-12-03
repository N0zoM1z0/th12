#pragma once
#include "RenderBatch.hpp"
#include "CameraVector.hpp"
#include "AnimationVmId.hpp"
#include <stddef.h>

struct AnimationBindingVmView;
struct AnimationBindingNodeView
{
    AnimationBindingVmView *vm;
    AnimationBindingNodeView *next;
};

// Independent partial view: no original VM allocation extent is asserted.
struct AnimationBindingVmView
{
    unsigned int id;
    unsigned char unknown004[0x14 - 4];
    AnimationBindingNodeView *related;
    void *marker018;
    unsigned char unknown01c[0x40 - 0x1c];
    float scaleX, scaleY;
    unsigned char unknown048[0x430 - 0x48];
    CameraVector offset;
    unsigned char unknown43c[0x47c - 0x43c];
    unsigned int flags;
};
struct AnimationBindingListsView
{
    unsigned char unknown000[0x8856b8];
    AnimationBindingNodeView *first;
    unsigned int unknown8856bc;
    AnimationBindingNodeView *second;
};
typedef char BindingVmRelatedOffset[(offsetof(AnimationBindingVmView, related) == 0x14) ? 1 : -1];
typedef char BindingVmScaleOffset[(offsetof(AnimationBindingVmView, scaleX) == 0x40) ? 1 : -1];
typedef char BindingVmOffsetOffset[(offsetof(AnimationBindingVmView, offset) == 0x430) ? 1 : -1];
typedef char BindingVmFlagsOffset[(offsetof(AnimationBindingVmView, flags) == 0x47c) ? 1 : -1];
typedef char BindingFirstListOffset[(offsetof(AnimationBindingListsView, first) == 0x8856b8) ? 1 : -1];
typedef char BindingSecondListOffset[(offsetof(AnimationBindingListsView, second) == 0x8856c0) ? 1 : -1];

AnimationVmView *__stdcall FindAnimationVmById(RenderBatchView *renderer, AnimationVmId id);
AnimationVmView *__stdcall ClearMissingAnimationId(unsigned int *id);
int __stdcall ValidateSecondaryAnimationId(unsigned int *id);
void __stdcall ReleaseSecondaryAnimation(AnimationVmId id);
void __stdcall CopyAnimationVmOffsetA(AnimationVmId id, const CameraVector *position);
void __stdcall CopyAnimationVmOffsetB(AnimationVmId id, const CameraVector *position);
void __stdcall PositionSecondaryAnimation(AnimationVmId id, const CameraVector *position);
void __stdcall PositionSecondaryAnimationVm(AnimationVmView *vm, const CameraVector *position);
CameraVector *__stdcall GetAnimationVmOffset(RenderBatchView *renderer, AnimationVmId id);
