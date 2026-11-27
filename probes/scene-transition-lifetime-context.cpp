#include "SceneTransition.hpp"

// Genuine lifetime operations and the native auxiliary callback installation.
// This address-anchor producer is never executed.
extern "C" int __stdcall SceneTransitionLifetimeProbe(SceneTransitionView *transition,int operation)
{
    if(operation==0){transition->~SceneTransitionView();return 0;}
    if(operation==1)return ReleaseSceneTransitionCallback(transition);
    transition->updateChain->auxiliaryCallback=ReleaseSceneTransitionCallback;
    return g_ChainManager->ExecuteUpdateChain();
}
