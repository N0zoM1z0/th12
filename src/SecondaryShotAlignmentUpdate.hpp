#pragma once
#include "SecondaryShots.hpp"

// The update slot at 004AEBE0 selects a target, waits for vertical alignment,
// signals the shot animation, and launches horizontally four timer frames later.
int __fastcall UpdateSecondaryAlignmentShot(SecondaryActorReferencesView *owner,
    SecondaryShotView *shot);
