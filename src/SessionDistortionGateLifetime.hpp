#pragma once
#include "StageSceneObjects.hpp"
#include <string.h>

// Complete C0h allocation follows 40DAA0. StageSceneObjects.hpp keeps its
// independent flag-only projection; original nominal identity is unknown.
struct SessionDistortionGateStorageView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    unsigned int unknown010;
    unsigned int animationIds[3];
    unsigned int unknown020;
    SceneVmTimer time;
    unsigned char unknown038[0x44];
    unsigned char flags;
    unsigned char unknown07d[0x43];
    SessionDistortionGateStorageView()
    {
        memset(this, 0, sizeof(*this));
        stateFlags |= 2;
        g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(this);
    }
};
typedef char SessionDistortionGateLayout[(sizeof(SessionDistortionGateStorageView)==0xc0 &&
    offsetof(SessionDistortionGateStorageView,animationIds)==0x14 &&
    offsetof(SessionDistortionGateStorageView,time)==0x24 &&
    offsetof(SessionDistortionGateStorageView,flags)==0x7c) ? 1 : -1];

int __fastcall SessionDistortionUpdateCallback(void *);
int __fastcall SessionDistortionDrawCallback(void *);
int __stdcall InitializeSessionDistortionGate(StageDistortionGateView *);
void DestroySessionDistortionGate(StageDistortionGateView *);
StageDistortionGateView *__cdecl CreateSessionDistortionGate();
