#pragma once
#include "RuntimeSessionLifetime.hpp"
#include "SceneAnimationVm.hpp"
#include <string.h>

// Complete6Ch allocation from44A230; unknown fields retain physical storage.
struct SessionThreeChainOwner4534View
{
    unsigned int stateFlags,unknown004;
    ChainElement *updateChain,*drawChain;
    SceneVmTimer time;
    ChainElement *auxiliaryChain;
    unsigned char unknown028[0x14];
    unsigned int animationId;
    unsigned char unknown040[0x2c];
    SessionThreeChainOwner4534View()
    {
        memset(this,0,sizeof(*this));stateFlags|=2u;g_SessionOwner4534=this;
    }
    ~SessionThreeChainOwner4534View(){DestroySessionOwner4534(this);}
};
typedef char SessionThreeChainOwner4534Layout[(sizeof(SessionThreeChainOwner4534View)==0x6c &&
    offsetof(SessionThreeChainOwner4534View,time)==0x10 &&
    offsetof(SessionThreeChainOwner4534View,auxiliaryChain)==0x24 &&
    offsetof(SessionThreeChainOwner4534View,animationId)==0x3c)?1:-1];

int __fastcall SessionOwner4534UpdateCallback(void *context);
int __fastcall SessionOwner4534DrawCallback(void *context);
int __fastcall SessionOwner4534AuxiliaryCallback(void *context);
int __stdcall InitializeSessionOwner4534(SessionThreeChainOwner4534View *self);
SessionThreeChainOwner4534View *__cdecl CreateSessionOwner4534();
