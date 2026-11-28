#include "SessionActorRecordCleanup.hpp"
#include "SceneAnimationFactory.hpp"

// Independent real record/filter inputs and the generic factory contract.
// This diagnostic address-anchor image is never executed as a game.
extern "C" int __stdcall SessionActorRecordCleanupProbe(int operation,
    SessionActorFileRecordView *record, int filter, void *file, int script,
    int layer, const CameraVector *position, unsigned int flags, AnimationVmId *id)
{
    switch (operation)
    {
    case 0: return BeginSessionActorRecordCleanup(record);
    case 1: SweepSessionActorRecords(filter); break;
    case 2: *id = CreateSceneAnimationVmId(file, script, layer, position, flags); break;
    }
    return 0;
}
