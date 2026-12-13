#include "SecondaryActorRecordTransforms.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionActorRecordCleanup.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
__forceinline CameraVector Difference(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x - right.x, left.y - right.y, left.z - right.z};
    return result;
}
struct RecordMotionHookParameters
{
    int moveReference;
    unsigned char unknown004[0xc];
    float radius;
    unsigned char unknown014[8];
    float motion;
};
typedef char RecordMotionHookLayout[
    (offsetof(RecordMotionHookParameters, radius) == 0x10 &&
     offsetof(RecordMotionHookParameters, motion) == 0x1c) ? 1 : -1];
}

int __stdcall AdjustSecondaryRecordMotion(SecondaryActorConstructionState *state)
{
    const RecordMotionHookParameters &parameters =
        *reinterpret_cast<const RecordMotionHookParameters *>(state->unknown23c);
    float magnitude;
    if (parameters.moveReference == 1)
    {
        CameraVector position =
            reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position;
        CameraVector difference = Difference(state->world.position, position);
        difference.z = 0.0f;
        magnitude = parameters.motion;
        D3DXVec3Normalize(&difference, &difference);
        difference.x *= magnitude;
        difference.y *= magnitude;
        difference.z *= magnitude;
        position.x += difference.x;
        position.y += difference.y;
        position.z += difference.z;
        QuantizeSecondaryReferencePosition(&position);
    }

    SessionActorFileRecordView *record =
        reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles)->records;
    for (int remaining = 2000; remaining; --remaining, ++record)
    {
        SessionActorRecordEmissionFields &fields = EmissionFields(record);
        if (!(fields.flags & 1) || fields.state != 1 ||
            EmissionDescriptor(fields.descriptor).script != 38)
            continue;
        magnitude = -parameters.motion;
        fields.speed = magnitude;
        reinterpret_cast<ActorInstructionPair *>(&fields.velocity)->SetPolar(fields.angle, magnitude);
        float dx = state->world.position.x - fields.position.x;
        float dy = state->world.position.y - fields.position.y;
        magnitude = parameters.radius;
        if (dx * dx + dy * dy < magnitude * magnitude * 0.25)
            BeginSessionActorRecordCleanup(record);
    }
    return 0;
}
