#pragma once
#include "AnimationVmInstruction.hpp"
#include "AnimationVmArguments.hpp"
#include "AnimationVmTweenSetup.hpp"
#include "AnimationDrawingViews.hpp"
#include "SceneAnimationVm.hpp"

struct AnimationVmExecutionView;
typedef int (__thiscall *AnimationVmExecutionHook)(AnimationVmExecutionView *);
typedef int (__fastcall *AnimationVmSpriteSelector)(AnimationVmExecutionView *, int);

// Full allocation projection for execution; no new VM allocation or nominal class.
struct AnimationVmExecutionView
{
    unsigned int id;
    unsigned char unknown004[0x20 - 4];
    int layer;
    CameraVector rotation, angularVelocity;
    AnimationVmExecutionView *parent;
    AnimationFloatPair scale, scaleVelocity, secondaryScale;
    float width, height;
    AnimationFloatPair uvOffset;
    StageTimerView time;
    AnimationFloatPair uvCorners[4];
    StageVectorTween positionTween;
    AnimationIntVectorTween colorTween;
    AnimationIntScalarTween alphaTween;
    StageVectorTween rotationTween;
    AnimationFloatPairTween scaleTween, secondaryScaleTween;
    AnimationIntVectorTween secondaryColorTween;
    AnimationIntScalarTween secondaryAlphaTween;
    AnimationFloatScalarTween uVelocityTween, vVelocityTween;
    AnimationFloatPair uvVelocity;
    D3DMATRIX transform, savedTransform, textureTransform;
    AnimationQuadColor color, secondaryColor;
    short event, unknown3c6;
    StageTimerView savedTime;
    AnimationVmInstruction *savedInstruction;
    int spriteChangeTime;
    short spriteId;
    unsigned short fileId, unknown3e8;
    short scriptId;
    unsigned char *scriptStart;
    AnimationVmInstruction *instruction;
    AnimationSpriteView *sprite;
    SceneAnimationFileView *file;
    int integers[4];
    float reals[4];
    int extraIntegers[2];
    CameraVector position, offset, extraOffset, drawnCorners[4];
    void *generated;
    union
    {
        unsigned int flags;
        struct
        {
            unsigned int eventActive : 1;
            unsigned int flags1To4 : 4;
            unsigned int blendMode : 3;
            unsigned int flags8To13 : 6;
            unsigned int additiveOffset : 1;
            unsigned int flags15To22 : 8;
            unsigned int generatedMode : 5;
            unsigned int highFlags : 4;
        } primaryFlags;
    };
    union
    {
        unsigned int flags2;
        struct
        {
            unsigned int primaryRandom : 1;
            unsigned int pointFilter : 1;
            unsigned int unknownBit2 : 1;
            unsigned int solidText : 1;
            unsigned int frameUv : 1;
            unsigned int remainingFlags : 27;
        } secondaryFlags;
    };
    unsigned int unknown484;
    SceneVmUpdateCallback updateCallback;
    AnimationVmExecutionHook drawCallback;
    SceneVmReleaseCallback releaseCallback;
    AnimationVmEventCallback eventCallback;
    unsigned char unknown498[0x10];
    AnimationVmExecutionHook executionHook;
    AnimationVmSpriteSelector spriteSelector;
    unsigned int unknown4b0;
};
struct AnimationVmExecutionGlobals
{
    unsigned char unknown000[0x524];
    CameraVector additiveOffset;
};
extern CameraVector g_AnimationExternalVector;

typedef char AnimationVmExecutionLayout[
    (sizeof(AnimationVmExecutionView) == 0x4b4 &&
     offsetof(AnimationVmExecutionView, time) == 0x68 &&
     offsetof(AnimationVmExecutionView, positionTween) == 0x9c &&
     offsetof(AnimationVmExecutionView, secondaryColorTween) == 0x224 &&
     offsetof(AnimationVmExecutionView, uVelocityTween) == 0x29c &&
     offsetof(AnimationVmExecutionView, uvVelocity) == 0x2f4 &&
     offsetof(AnimationVmExecutionView, savedInstruction) == 0x3dc &&
     offsetof(AnimationVmExecutionView, instruction) == 0x3f0 &&
     offsetof(AnimationVmExecutionView, integers) == 0x3fc &&
     offsetof(AnimationVmExecutionView, position) == 0x424 &&
     offsetof(AnimationVmExecutionView, generated) == 0x478 &&
     offsetof(AnimationVmExecutionView, flags) == 0x47c &&
     offsetof(AnimationVmExecutionView, flags2) == 0x480 &&
     offsetof(AnimationVmExecutionView, executionHook) == 0x4a8 &&
     offsetof(AnimationVmExecutionView, spriteSelector) == 0x4ac &&
     offsetof(AnimationVmExecutionGlobals, additiveOffset) == 0x524) ? 1 : -1];
