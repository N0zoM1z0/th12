#pragma once
#include "SecondaryActorConstruction.hpp"
#include "SessionActorEmission.hpp"
#include "SecondaryActorStateUpdate.hpp"

// Additional physical roles in the existing state allocation. Indexed access
// remains unchecked, including the native overlap beyond the eight requests.
struct SecondaryInstructionRecordVectors
{
    CameraVector offsets[8], origins[8];
};
struct SecondaryInstructionSettings
{
    unsigned char unknown000[0x68];
    int difficulty;
    unsigned char unknown06c[0x8c - 0x6c];
    int rank;
};
typedef char SecondaryInstructionFieldLayouts[(
    sizeof(SecondaryInstructionRecordVectors) == 0xc0 &&
    sizeof(SessionActorEmissionRequest) == sizeof(SecondaryConstructionRecord) &&
    offsetof(SecondaryInstructionSettings, rank) == 0x8c) ? 1 : -1];

// Canonical callback tables at 4AF0FC/4AF118/4AF120. Definitions, complete
// table bounds and callback implementation ownership remain product work.
extern SecondaryStateUpdateHook g_SecondaryInstructionUpdateHooks[];
extern SecondaryStateDamageHook g_SecondaryInstructionDamageHooks[];
extern SecondaryStateContactHook g_SecondaryInstructionContactHooks[];
