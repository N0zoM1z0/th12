#include "SessionActorUpperSweep.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryItemFactory.hpp"
#include "StageSceneObjects.hpp"

int __fastcall IsSecondaryActorPositionOutside(const CameraVector *, float, float);

namespace
{
struct UpperSweepDistortion
{
    unsigned char unknown000[0x78];
    int phase;
    unsigned int flags;
};
}

__declspec(noinline) void __stdcall DamageSecondaryActorsAboveLine(const CameraVector *center,
    float halfWidth, int emitItems)
{
    SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
    while (node)
    {
        SecondaryActorConstructionView *actor =
            reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
        SecondaryMasterActorNodeView *next = node->next;
        if (actor->state.flags & 0x800)
        {
            const CameraVector *position = &actor->state.world.position;
            if (position->x >= static_cast<double>(center->x) - halfWidth &&
                position->x <= static_cast<double>(center->x) + halfWidth &&
                position->y < center->y)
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

int __stdcall CleanupSessionActorRecordsAboveLine(SessionActorFilesStorageView *owner,
    const CameraVector *center, float halfWidth, int emitItems, int filter)
{
    SessionActorFileRecordView *record = owner->records;
    UpperSweepDistortion *gate = reinterpret_cast<UpperSweepDistortion *>(g_StageDistortionGate);
    if ((gate->flags & 1) && gate->phase >= 96 && gate->phase <= 99)
        halfWidth = static_cast<float>(halfWidth / 3.0);
    for (int remaining = 2000; remaining; ++record, --remaining)
    {
        SessionActorRecordAreaFields &fields =
            *reinterpret_cast<SessionActorRecordAreaFields *>(record);
        if (!record->state532 || record->state532 == 3 || (filter && fields.filterValue))
            continue;
        CameraVector *position = &fields.position;
        if (!(position->x < static_cast<double>(center->x) - halfWidth) &&
            !(position->x > static_cast<double>(center->x) + halfWidth) &&
            !(position->y > center->y))
        {
            BeginSessionActorRecordCleanup(record);
            if (!IsSessionActorPositionOutside(position, 2.0f, 2.0f) && emitItems)
                CreateSecondaryItem(9, position, -1.5707963705062866f, 0.6000000238418579f);
        }
    }
    DamageSecondaryActorsAboveLine(center, halfWidth, emitItems);
    return 0;
}
