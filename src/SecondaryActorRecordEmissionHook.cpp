#include "SecondaryActorRecordEmissionHook.hpp"
#include "SecondaryActorGlobals.hpp"
#include "SecondaryActorInstructionFields.hpp"
#include "SessionActorEmissionDispatch.hpp"

int __stdcall EmitSecondaryRecordsFromMatchingActors(SecondaryActorConstructionState *state)
{
    const SecondaryActorVariables &variables =
        *reinterpret_cast<const SecondaryActorVariables *>(state->unknown23c);
    int remainder = state->frame.current % variables.integers[1];
    SessionActorFilesStorageView *owner =
        reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    SessionActorFileRecordView *record = owner->records;
    if (!remainder)
    {
        const SecondaryInstructionRecordVectors &vectors =
            *reinterpret_cast<const SecondaryInstructionRecordVectors *>(state->unknown152c);
        for (int remaining = 2000; remaining; ++record, --remaining)
        {
            SessionActorRecordEmissionFields &fields = EmissionFields(record);
            if ((fields.flags & 1) && fields.state == 1 &&
                EmissionDescriptor(fields.descriptor).script == 161)
            {
                SessionActorEmissionRequest &request =
                    *reinterpret_cast<SessionActorEmissionRequest *>(&state->records[1]);
                const CameraVector &offset = vectors.values[1];
                CameraVector position = {fields.position.x + offset.x,
                    fields.position.y + offset.y, offset.z + fields.position.z};
                request.position = position;
                reinterpret_cast<SessionActorEmissionHostFields *>(owner)->minimumDistanceSquared =
                    *reinterpret_cast<float *>(&state->unknown16c8);
                EmitSessionActorRecords(&request);
                owner = reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
                reinterpret_cast<SessionActorEmissionHostFields *>(owner)->minimumDistanceSquared = 0.0f;
            }
        }
    }
    return 0;
}
