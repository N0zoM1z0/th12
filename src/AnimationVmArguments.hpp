#pragma once
#include "CameraVector.hpp"
#include "Random.hpp"
#include <stddef.h>

struct AnimationVmArgumentView
{
    unsigned char unknown000[0x24];
    CameraVector rotation;
    unsigned char unknown030[0x3fc - 0x30];
    int integers[4];
    float reals[4];
    int extraIntegers[2];
    CameraVector position;
    unsigned char unknown430[0x480 - 0x430];
    unsigned int flags2;
};
// Physical aliases inside the existing MainRuntime storage, not new globals.
struct AnimationVmGlobalArgumentView
{
    unsigned char unknown000[0x434];
    CameraVector vector434;
    unsigned char unknown440[0x458 - 0x440];
    CameraVector vector458;
};
typedef char AnimationVmArgumentLayout[
    (offsetof(AnimationVmArgumentView, integers) == 0x3fc &&
     offsetof(AnimationVmArgumentView, reals) == 0x40c &&
     offsetof(AnimationVmArgumentView, extraIntegers) == 0x41c &&
     offsetof(AnimationVmArgumentView, position) == 0x424 &&
     offsetof(AnimationVmArgumentView, flags2) == 0x480 &&
     offsetof(AnimationVmGlobalArgumentView, vector458) == 0x458) ? 1 : -1];

extern RandomStateView g_PrimaryRandomState, g_TextRandomState;
// Native integer arms retain the full integer in ST0; float-valued arms promote.
double __stdcall ReadAnimationFloatArgument(AnimationVmArgumentView *self, float value);
int __stdcall ReadAnimationIntArgument(AnimationVmArgumentView *self, int value);
float *__stdcall AnimationFloatDestination(AnimationVmArgumentView *self, float *argument);
int *__stdcall AnimationIntDestination(AnimationVmArgumentView *self, int *argument);
