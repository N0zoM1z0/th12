#include "SessionActorRectangleSweep.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryItemFactory.hpp"
#include "SessionObjectRectangleAreaService.hpp"
#include "SessionLowerCleanup.hpp"
#include "StageSceneObjects.hpp"

int __fastcall IsSecondaryActorPositionOutside(const CameraVector *, float, float);

// The original secondary-actor continuation deliberately has the opposite
// ordered comparisons from the ordinary record loop. Preserve that behavior,
// including the negative-size case; do not turn it into an intersection test.
__declspec(noinline) void __stdcall DamageSecondaryActorsInRectangle(const CameraVector *center,
    const CameraVector *size, int emitItems)
{
    SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
    while (node)
    {
        SecondaryActorConstructionView *actor = reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
        SecondaryMasterActorNodeView *next = node->next;
        if (actor->state.flags & 0x800)
        {
            const CameraVector *position = &actor->state.world.position;
            if (center->x - size->x * 0.5 > position->x &&
                position->x > center->x + size->x * 0.5 &&
                center->y - size->y * 0.5 > position->y &&
                position->y > center->y + size->y * 0.5)
            {
                SecondaryCounterView &counter = actor->state.counter;
                if (counter.flags & 1)
                {
                    int baseline = counter.baseline;
                    counter.scaled = static_cast<int>(static_cast<unsigned int>(counter.scaled) - 99999u);
                    int difference = static_cast<int>(static_cast<unsigned int>(counter.scaled) -
                        static_cast<unsigned int>(baseline) * 7u);
                    counter.value = static_cast<int>(static_cast<unsigned int>(difference / 7) + baseline);
                }
                else counter.value = static_cast<int>(static_cast<unsigned int>(counter.value) - 99999u);
                if (!IsSecondaryActorPositionOutside(position, 2.0f, 2.0f) && emitItems)
                    CreateSecondaryItem(9, position, -1.5707963705062866f, 0.6000000238418579f);
            }
        }
        node = next;
    }
}

__declspec(noinline) int __stdcall CleanupSessionActorRecordsInRectangle(const CameraVector *center,
    const CameraVector *size, int emitItems)
{
    SessionActorFilesStorageView *host = reinterpret_cast<SessionActorFilesStorageView *>(g_SecondaryActorFiles);
    SessionActorFileRecordView *record = host->records;
    for (int remaining = 2000; remaining; --remaining, ++record)
    {
        SessionActorRecordAreaFields &fields = *reinterpret_cast<SessionActorRecordAreaFields *>(record);
        if (!record->state532 || record->state532 == 3 || fields.filterValue) continue;
        CameraVector *position = &fields.position;
        // Unlike the laser rectangle, native compares the extended half-size
        // expressions directly and does not capture rounded float bounds.
        if (!(center->x - size->x * 0.5 > position->x) &&
            !(position->x > center->x + size->x * 0.5) &&
            !(center->y - size->y * 0.5 > position->y) &&
            !(position->y > center->y + size->y * 0.5))
        {
            BeginSessionActorRecordCleanup(record);
            if (!IsSessionActorPositionOutside(position, 2.0f, 2.0f) && emitItems)
                CreateSecondaryItem(9, position, -1.5707963705062866f, 0.6000000238418579f);
        }
    }
    DamageSecondaryActorsInRectangle(center, size, emitItems);
    return 0;
}

namespace
{
struct SessionOwnerRectangleFields
{
    unsigned char unknown000[0x508];
    float sweepX;
};
struct RectangleSweepGate
{
    unsigned char unknown000[0x7c];
    unsigned int flags;
};
typedef char RectangleSweepLayout[(offsetof(SessionOwnerRectangleFields, sweepX) == 0x508 &&
    offsetof(RectangleSweepGate, flags) == 0x7c) ? 1 : -1];
}

int __stdcall SweepSessionOwner43c4Rectangle(SessionVmOwner43c4View *owner)
{
    CameraVector size = {160.0f, 448.0f, 0.0f};
    CameraVector center = {reinterpret_cast<SessionOwnerRectangleFields *>(owner)->sweepX, 224.0f, 0.0f};
    CleanupSessionActorRecordsInRectangle(&center, &size,
        ~reinterpret_cast<RectangleSweepGate *>(g_StageDistortionGate)->flags & 1u);
    ApplyRectangleToSessionObjects(&center, &size,
        ~reinterpret_cast<RectangleSweepGate *>(g_StageDistortionGate)->flags & 1u);
    return 0;
}
