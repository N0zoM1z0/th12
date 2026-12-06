#include "SessionActorEmissionFields.hpp"
#include "SessionActorEmissionDispatch.hpp"
#include "SceneAnimationPreservingBinding.hpp"
#include "SceneAnimationFactory.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SoundEffectEnqueue.hpp"
#include "Random.hpp"
#include "AngleMath.hpp"

// Keep real service inputs independent in the whole recursive owner context.
// This address-anchor image is a codegen diagnostic and is never executed.
extern "C" int __stdcall SessionActorEmissionProbe(int mode,
    SessionActorFilesStorageView *owner, const SessionActorEmissionRequest *request,
    SessionActorFileRecordView *record, const CameraVector *position,
    int column, int row, float referenceAngle, unsigned int flags, RandomStateView *random)
{
    if (mode == 1) return CreateSessionActorRecord(owner, request, column, row, referenceAngle);
    if (mode == 2) { UpdateSessionActorRecordControls(record); return 0; }
    if (mode == 3)
    { BindSceneAnimationScriptPreservingVm(reinterpret_cast<SceneAnimationFileView *>(owner->file), &record->vm, column); return 0; }
    if (mode == 4) return CreateSceneAnimationVmId(owner->file, column, row, position, flags).value;
    if (mode == 5) { QueueMenuSound(column); return 0; }
    if (mode == 6) { QueuePositionedSound(column, referenceAngle); return 0; }
    if (mode == 7) { SetStageTimer(&record->firstTime, column); return 0; }
    if (mode == 8) { record->vm.Reset(); return 0; }
    if (mode == 9) return SecondaryActorReferenceAngle(position) != referenceAngle;
    if (mode == 10) return RandomNext32(random);
    if (mode == 11) return AddAngles(referenceAngle, request->angle) != request->spread;
    return EmitSessionActorRecords(request);
}
