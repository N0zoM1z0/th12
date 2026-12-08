#pragma once
#include "SecondaryActorConstruction.hpp"
#include "SessionActorEmission.hpp"
#include "SecondaryActorStateUpdate.hpp"

// The native state keeps eight offset vectors followed immediately by eight
// origin vectors. Indexed access remains unchecked, including the overlap
// beyond the eight actor-emission requests.
enum { SecondaryInstructionRecordVectorCount = 8 };
struct SecondaryInstructionRecordVectors
{
    CameraVector values[SecondaryInstructionRecordVectorCount * 2];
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
    sizeof(((SecondaryInstructionRecordVectors *)0)->values) ==
        2 * SecondaryInstructionRecordVectorCount * sizeof(CameraVector) &&
    sizeof(SessionActorEmissionRequest) == sizeof(SecondaryConstructionRecord) &&
    offsetof(SecondaryInstructionSettings, rank) == 0x8c) ? 1 : -1];

// Observed callback pointer runs at 4AF0FC/4AF118/4AF120. The maintained
// definitions use actual member bodies; original complete bounds and canonical
// data placement remain product work.
extern SecondaryStateUpdateHook g_SecondaryInstructionUpdateHooks[];
extern SecondaryStateDamageHook g_SecondaryInstructionDamageHooks[];
extern SecondaryStateContactHook g_SecondaryInstructionContactHooks[];
