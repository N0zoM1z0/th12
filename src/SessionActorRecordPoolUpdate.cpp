#include "SessionActorFilesLifetime.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SessionActorRecordTick.hpp"
#include "RuntimeSessionLifetime.hpp"

namespace
{
struct SessionActorDrawLists
{
    unsigned char unknown000[0x14];
    SessionActorFileRecordView *first[6], *last[6];
    unsigned char unknown044[0x18];
    int liveCount;
};
struct SessionActorDrawLink
{
    unsigned char unknown000[0x538];
    SessionActorFileRecordView *next;
};
struct SessionActorDialogueFlags
{
    unsigned char unknown000[0x60];
    unsigned int flags;
};
typedef char SessionActorDrawListLayout[(
    offsetof(SessionActorDrawLists, first) == 0x14 &&
    offsetof(SessionActorDrawLists, last) == 0x2c &&
    offsetof(SessionActorDrawLists, liveCount) == 0x5c &&
    offsetof(SessionActorDrawLink, next) == 0x538 &&
    offsetof(SessionActorRecordEmissionFields, metadataScript) == 0x54c &&
    offsetof(SessionActorDialogueFlags, flags) == 0x60) ? 1 : -1];

__forceinline SessionActorFileRecordView *&DrawSuccessor(SessionActorFileRecordView *record)
{
    return reinterpret_cast<SessionActorDrawLink *>(record)->next;
}
}

int UpdateSessionActorRecordPool(SessionActorFilesStorageView *owner)
{
    SessionActorDrawLists &lists = *reinterpret_cast<SessionActorDrawLists *>(owner);
    lists.liveCount = 0;
    for (int layer = 5; layer >= 0; --layer) lists.first[layer] = 0;
    for (int layer = 5; layer >= 0; --layer) lists.last[layer] = 0;
    SessionActorFileRecordView *record = owner->records;
    for (int i = 0; i < 2000; ++i, ++record)
    {
        if (!record->state532) continue;
        const SessionActorDialogueFlags *dialogue =
            reinterpret_cast<const SessionActorDialogueFlags *>(g_SecondaryDialogueSession);
        // This pause combination keeps the live list and frame timer updated,
        // but skips controls, contact and interpretation for this pass.
        if (!dialogue || !(dialogue->flags & 2) || !(dialogue->flags & 0x400))
            if (TickSessionActorRecord(record)) continue;

        SessionActorRecordEmissionFields &self = EmissionFields(record);
        int layer = self.metadataScript;
        if (lists.first[layer]) DrawSuccessor(lists.last[layer]) = record;
        else lists.first[layer] = record;
        lists.last[self.metadataScript] = record;
        DrawSuccessor(record) = 0;
        ++lists.liveCount;

        SceneVmTimer &timer = self.firstTime;
        int current = timer.current;
        timer.previous = current;
        const float *scale = timer.scale;
        if (*scale > 0.9900000095367432 && 1.0099999904632568f > *scale)
        {
            timer.current = static_cast<int>(static_cast<unsigned int>(current) + 1u);
            timer.fraction = static_cast<float>(timer.fraction + 1.0);
        }
        else
        {
            float fraction = timer.fraction + *scale;
            timer.fraction = fraction;
            timer.current = static_cast<int>(fraction);
        }
    }
    return 1;
}
