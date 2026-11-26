#pragma once
#include "SceneAnimationVm.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <string.h>

// Observed nontrivial members and stride; original nominal types are unknown.
struct SessionRetainedPoolRecordView
{
    SceneAnimationVmView primaryVm, secondaryVm;
    unsigned char unknown968[0x20];
    SceneVmTimer firstTime, secondTime;
    unsigned char unknown9b0[0x28];
    SessionRetainedPoolRecordView();
    ~SessionRetainedPoolRecordView();
};
struct SessionRetainedPoolStorageView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    unsigned int unknown010;
    SessionRetainedPoolRecordView records[2664];
    unsigned int unknown666fd4, count, unknown666fdc, cursor;
    SessionRetainedPoolStorageView();
    ~SessionRetainedPoolStorageView();
};
typedef char SessionRetainedPoolStorageLayout[(
    sizeof(SessionRetainedPoolRecordView)==0x9d8 &&
    offsetof(SessionRetainedPoolRecordView,secondaryVm)==0x4b4 &&
    offsetof(SessionRetainedPoolRecordView,firstTime)==0x988 &&
    offsetof(SessionRetainedPoolRecordView,secondTime)==0x99c &&
    offsetof(SessionRetainedPoolStorageView,records)==0x14 &&
    sizeof(((SessionRetainedPoolStorageView *)0)->records)==0x666fc0 &&
    offsetof(SessionRetainedPoolStorageView,count)==offsetof(SessionRetainedPoolPrefixView,count) &&
    offsetof(SessionRetainedPoolStorageView,cursor)==offsetof(SessionRetainedPoolPrefixView,cursor) &&
    sizeof(SessionRetainedPoolStorageView)==0x666fe4) ? 1 : -1];

// Native factory inlines this construction while an independent copy remains.
inline SessionRetainedPoolStorageView::SessionRetainedPoolStorageView()
{
    memset(this,0,sizeof(*this));
    stateFlags|=2;
    g_SessionRetainedPool=reinterpret_cast<SessionRetainedPoolPrefixView *>(this);
}
int __fastcall SessionRetainedPoolUpdateCallback(void *);
int __fastcall SessionRetainedPoolDrawCallback(void *);
int __stdcall InitializeSessionRetainedPool(SessionRetainedPoolStorageView *);
SessionRetainedPoolStorageView *__cdecl CreateSessionRetainedPool();
void __cdecl ReleaseSessionRetainedPool();
