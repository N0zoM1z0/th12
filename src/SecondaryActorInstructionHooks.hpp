#pragma once
#include "SecondaryActorInstructionFields.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include <Windows.h>

// Read interfaces only: canonical initializers, complete bounds, original
// constness and product placement are not supplied by these declarations.
extern const int g_SecondaryHookScoreValues[];
extern const char g_SecondaryHookScoreFormat[];
extern "C" ActorInstructionPair *WINAPI D3DXVec2Normalize(ActorInstructionPair *, const ActorInstructionPair *);
