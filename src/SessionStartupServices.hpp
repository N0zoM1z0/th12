#pragma once
#include "AnimationVmId.hpp"
#include <stddef.h>

// Independent extension of the existing main-runtime prefix.
struct RuntimeLoadingPresentationView
{
    unsigned char unknown000[0x93c];
    int state;
    void Finish();
    void Cancel();
};
typedef char LoadingPresentationLayout[(
    offsetof(RuntimeLoadingPresentationView,state)==0x93c &&
    sizeof(RuntimeLoadingPresentationView)==0x940)?1:-1];

extern AnimationVmId g_RuntimeLoadingAnimations[3];
extern int g_RuntimeLoadingGate;
int __fastcall RuntimeSessionDrawCallback(void *context);
