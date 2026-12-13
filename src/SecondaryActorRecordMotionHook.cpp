#include "SecondaryActorRecordTransforms.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionActorRecordCleanup.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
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
    if (parameters.moveReference == 1)
    {
        CameraVector position =
            reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences)->position;
        CameraVector difference = {state->world.position.x - position.x,
            state->world.position.y - position.y, state->world.position.z - position.z};
        difference.z = 0.0f;
        float movement = parameters.motion;
        D3DXVec3Normalize(&difference, &difference);
        difference.x *= movement;
        difference.y *= movement;
        difference.z *= movement;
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
        fields.angle = -parameters.motion;
        reinterpret_cast<ActorInstructionPair *>(&fields.velocity)->SetPolar(fields.angle, fields.speed);
        float dx = state->world.position.x - fields.position.x;
        float dy = state->world.position.y - fields.position.y;
        float radius = parameters.radius;
        if (radius * radius * 0.25 > dx * dx + dy * dy)
            BeginSessionActorRecordCleanup(record);
    }
    return 0;
}
