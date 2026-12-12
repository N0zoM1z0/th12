#pragma once

struct SecondaryActorConstructionState;

extern const char g_SecondaryRecordReplacementScript[];

int __stdcall SpawnSecondaryRecordReplacements(const SecondaryActorConstructionState *state);
