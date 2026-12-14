#pragma once

struct SecondaryActorConstructionState;

// State-relative counterpart of the actor-relative exclusion query.
int __stdcall SecondaryActorStateHasTrackingExclusionFlags(const SecondaryActorConstructionState *self);
