#pragma once
#include "RuntimeSessionLifetime.hpp"
#include "AnimationDocument.hpp"
#include <string.h>

// Complete24h allocation at40FB00; the existing cleanup view remains unchanged.
struct SessionFileOwner43d4View
{
    unsigned int stateFlags,unknown004;
    ChainElement *updateChain,*drawChain;
    AnimationDocumentView *file;
    unsigned char unknown014[0x10];
    SessionFileOwner43d4View()
    {
        memset(this,0,sizeof(*this));stateFlags|=2u;g_SessionOwner43d4=this;
    }
    ~SessionFileOwner43d4View(){DestroySessionOwner43d4(this);}
};
typedef char SessionFileOwner43d4Layout[(sizeof(SessionFileOwner43d4View)==0x24 &&
    offsetof(SessionFileOwner43d4View,updateChain)==8 &&
    offsetof(SessionFileOwner43d4View,drawChain)==0x0c &&
    offsetof(SessionFileOwner43d4View,file)==0x10)?1:-1];

extern const char g_GameplayBulletAnimationFile[],g_SessionOwner43d4LoadError[];
int __fastcall SessionOwner43d4UpdateCallback(void *context);
int __fastcall SessionOwner43d4DrawCallback(void *context);
int __stdcall InitializeSessionOwner43d4(SessionFileOwner43d4View *self);
SessionFileOwner43d4View *__cdecl CreateSessionOwner43d4();
