#include "SecondaryActorInstructionFields.hpp"

// The observed pointer runs. Original nominal declarations and final product
// placement remain separate from these compiler-checked four-byte members.
SecondaryStateUpdateHook g_SecondaryInstructionUpdateHooks[] = {
    0, &SecondaryActorConstructionState::PullNearbyRecords,
    &SecondaryActorConstructionState::PublishHookScore,
    &SecondaryActorConstructionState::SplitLaserRecords,
    &SecondaryActorConstructionState::CreateLinesFromRecords,
    &SecondaryActorConstructionState::ScatterLaserRecords,
    &SecondaryActorConstructionState::TrackRecordScale
};
SecondaryStateDamageHook g_SecondaryInstructionDamageHooks[] = {
    0, &SecondaryActorConstructionState::ComputeRingDamage
};
SecondaryStateContactHook g_SecondaryInstructionContactHooks[] = {
    0, &SecondaryActorConstructionState::CheckHookContact
};
