#pragma once
#include "PauseRecordRelease.hpp"
#include "Chain.hpp"
#include <stddef.h>

// Complete native allocation, with only observed timing fields interpreted.
#pragma pack(push,4)
struct PauseRecordTimingView
{
    unsigned int flags;
    unsigned int unknown004;
    ChainElement *updateChain, *drawChain;
    unsigned int unknown010;
    double last;
    int overRateCount;
    unsigned int frames;
    double elapsed, limit;
    float rate;
    unsigned char unknown038[0x54];
};
#pragma pack(pop)
typedef char PauseRecordTimingStorageLayout[(sizeof(PauseRecordTimingView)==0x8c &&
    offsetof(PauseRecordTimingView,drawChain)==0xc && offsetof(PauseRecordTimingView,last)==0x14 &&
    offsetof(PauseRecordTimingView,elapsed)==0x24 && offsetof(PauseRecordTimingView,rate)==0x34)?1:-1];
int __stdcall InitializePauseRecordTiming(PauseRecordTimingView *self);
PauseRecordTimingView *__cdecl CreatePauseRecordTiming();
PauseRecordTimingView *__stdcall DestroyAndFreePauseRecordTiming(PauseRecordTimingView *self);
void __cdecl DeleteGlobalPauseRecordTiming();
int __stdcall DrawPauseRecordTiming(PauseRecordTimingView *self);
int __fastcall PauseRecordTimingDrawCallback(void *context);
