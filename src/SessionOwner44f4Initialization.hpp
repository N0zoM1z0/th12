#pragma once
#include "RuntimeSessionLifetime.hpp"
#include "LaserDataConstruction.hpp"
#include "AnimationDocument.hpp"
#include <string.h>

// Complete490h allocation from4281C0. The embedded list sentinel is constructed
// before the native owner's whole-allocation clear, including its vtable word.
struct SessionListOwner44f4View
{
    unsigned int stateFlags,unknown004;
    ChainElement *updateChain,*drawChain;
    LaserDataInf sentinel;
    LaserDataInf *last;
    int count,serial;
    unsigned char unknown470[0x18];
    AnimationDocumentView *file;
    unsigned int unknown48c;
    SessionListOwner44f4View()
    {
        memset(this,0,sizeof(*this));serial=0x10000;g_SessionOwner44f4=this;
    }
    ~SessionListOwner44f4View(){DestroySessionOwner44f4(this);}
};
typedef char SessionListOwner44f4Layout[(sizeof(SessionListOwner44f4View)==0x490 &&
    offsetof(SessionListOwner44f4View,sentinel)==0x10 &&
    offsetof(SessionListOwner44f4View,last)==0x464 &&
    offsetof(SessionListOwner44f4View,count)==0x468 &&
    offsetof(SessionListOwner44f4View,serial)==0x46c &&
    offsetof(SessionListOwner44f4View,file)==0x488)?1:-1];

extern const char g_GameplayBulletAnimationFile[],g_SessionOwner44f4LoadError[];
int __fastcall SessionOwner44f4UpdateCallback(void *context);
int __fastcall SessionOwner44f4DrawCallback(void *context);
int __cdecl UpdateSessionOwner44f4Nodes(SessionListOwner44f4View *self);
int __cdecl DrawSessionOwner44f4Nodes(SessionListOwner44f4View *self);
int __stdcall InitializeSessionOwner44f4(SessionListOwner44f4View *self);
SessionListOwner44f4View *__cdecl CreateSessionOwner44f4();
