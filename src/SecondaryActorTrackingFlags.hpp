#pragma once

struct SecondaryActorConstructionView;

// The two native tests are against the actor's existing state flags.
int __stdcall SecondaryActorHasTrackingExclusionFlags(
    const SecondaryActorConstructionView *actor);
