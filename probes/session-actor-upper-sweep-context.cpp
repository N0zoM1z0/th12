#include "SessionActorUpperSweep.hpp"

extern "C" int __stdcall SessionActorUpperSweepProbe(SessionActorFilesStorageView *owner,
    const CameraVector *center, float halfWidth, int emitItems, int filter)
{
    return CleanupSessionActorRecordsAboveLine(owner, center, halfWidth, emitItems, filter);
}
