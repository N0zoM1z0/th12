#pragma once
#include "Chain.hpp"
#include "SceneAnimationVm.hpp"
#include "SecondaryActorLifetime.hpp"

// Lifetime prefix only. The C59Ch factory and complex original constructor
// extend beyond these fields and are not reconstructed by this view.
struct SessionReferencesLifetimePrefixView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    AnimationFileView *file;
    SceneAnimationVmView primaryVm, secondaryVm;
    unsigned char unknown97c[0xb0];
    void *data;
    ~SessionReferencesLifetimePrefixView();
};
typedef char SessionReferencesLayout[(offsetof(SessionReferencesLifetimePrefixView,primaryVm)==0x14 &&
    offsetof(SessionReferencesLifetimePrefixView,secondaryVm)==0x4c8 &&
    offsetof(SessionReferencesLifetimePrefixView,data)==0xa2c) ? 1 : -1];
extern void *g_SessionRetainedReferencesData;
extern unsigned int g_StageResourceFlags;
void __cdecl ReleaseSessionReferences();
