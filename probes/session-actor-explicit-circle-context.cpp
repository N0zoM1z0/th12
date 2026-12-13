#include "SessionActorExplicitCircle.hpp"

// The primary real caller is the explicit-owner record sweep; preserve its
// independent inputs and the complete actor continuation.
extern "C" int __stdcall SessionActorExplicitCircleProbe(SessionActorFilesStorageView *owner,
    const CameraVector *center, float radius, int emitItems, int filter)
{
    return CleanupSessionActorRecordsInOwnedCircle(owner, center, radius, emitItems, filter);
}
