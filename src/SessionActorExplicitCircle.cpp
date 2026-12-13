#include "SessionActorExplicitCircle.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryItemFactory.hpp"
#include "StageSceneObjects.hpp"

namespace
{
struct CircleDistortionGate
{
    unsigned char unknown000[0x78];
    int phase;
    unsigned int flags;
};
typedef char CircleDistortionLayout[(offsetof(CircleDistortionGate, phase) == 0x78 &&
    offsetof(CircleDistortionGate, flags) == 0x7c) ? 1 : -1];
}

__declspec(noinline) void __stdcall DamageSecondaryActorsInOwnedCircle(
    const CameraVector *center, float radius, int emitItems)
{
    SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
    if (!node) return;
    do
    {
        SecondaryActorConstructionView *actor =
            reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
        SecondaryMasterActorNodeView *next = node->next;
        if (actor->state.flags & 0x800)
        {
            const CameraVector *position = &actor->state.world.position;
            CameraVector delta;
            delta.x = position->x - center->x;
            delta.y = position->y - center->y;
            float reach = radius + 16.0;
            float squared = delta.x * delta.x + delta.y * delta.y;
            if (squared <= reach * reach)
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
                if (!(position->x + 2.0 <= -192.0 || position->x - 2.0 >= 192.0 ||
                    position->y + 2.0 <= 0.0 || position->y - 2.0 >= 448.0) && emitItems)
                    CreateSecondaryItem(9, position, -1.5707963705062866f, 0.6000000238418579f);
            }
        }
        node = next;
    } while (node);
}

int __stdcall CleanupSessionActorRecordsInOwnedCircle(SessionActorFilesStorageView *owner,
    const CameraVector *center, float radius, int emitItems, int filter)
{
    SessionActorFileRecordView *record = owner->records;
    CircleDistortionGate *gate = reinterpret_cast<CircleDistortionGate *>(g_StageDistortionGate);
    if ((gate->flags & 1) && gate->phase >= 96 && gate->phase <= 99)
        radius = static_cast<float>(radius / 3.0);
    for (int remaining = 2000; remaining; --remaining, ++record)
    {
        SessionActorRecordAreaFields &fields = *reinterpret_cast<SessionActorRecordAreaFields *>(record);
        if (!record->state532 || record->state532 == 3 || (filter && fields.filterValue))
            continue;
        CameraVector *position = &fields.position;
        CameraVector delta;
        delta.x = position->x - center->x;
        delta.y = position->y - center->y;
        float reach = static_cast<float>(fields.width * 0.5 + radius);
        float squared = delta.x * delta.x + delta.y * delta.y;
        if (!(squared > reach * reach))
        {
            BeginSessionActorRecordCleanup(record);
            if (!IsSessionActorPositionOutside(position, 2.0f, 2.0f) && emitItems)
                CreateSecondaryItem(9, position, -1.5707963705062866f, 0.6000000238418579f);
        }
    }
    DamageSecondaryActorsInOwnedCircle(center, radius, emitItems);
    return 0;
}
