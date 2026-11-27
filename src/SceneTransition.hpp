#pragma once
#include "Chain.hpp"
#include "StageScript.hpp"

// Complete 44h allocation; names are source views, not original class identity.
struct SceneTransitionView
{
    unsigned int flags,unknown004;
    ChainElement *updateChain,*drawChain;
    int kind,unknown014,alpha,duration;
    unsigned int value0,value1,value2;
    int phase;
    StageTimerView time;
    SceneTransitionView(){time.flags&=~1u;}
    ~SceneTransitionView();
};
typedef char SceneTransitionLayout[(sizeof(SceneTransitionView)==0x44 &&
    offsetof(SceneTransitionView,updateChain)==8 &&
    offsetof(SceneTransitionView,alpha)==0x18 &&
    offsetof(SceneTransitionView,time)==0x30)?1:-1];

int __fastcall ReleaseSceneTransitionCallback(void *context);
