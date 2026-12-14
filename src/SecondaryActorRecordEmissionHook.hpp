#pragma once

struct SecondaryActorConstructionState;

// Periodic emission from matching live records using the second actor request.
int __stdcall EmitSecondaryRecordsFromMatchingActors(SecondaryActorConstructionState *state);
