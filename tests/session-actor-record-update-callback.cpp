#include "SessionActorRecordUpdateCallback.hpp"
#include "SessionActorEmissionFields.hpp"
#include "SessionActorRecordTick.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SecondaryDialogueSessionView *g_SecondaryDialogueSession;

namespace
{
SessionActorFilesStorageView *owner;
unsigned char dialogue[0x64];
float scale = 1.0f;
int ticks;
SessionActorFileRecordView *seen[2];

SessionActorFileRecordView *Head(int layer)
{
    return reinterpret_cast<SessionActorFileRecordView **>(
        reinterpret_cast<unsigned char *>(owner) + 0x14)[layer];
}
SessionActorFileRecordView *Link(SessionActorFileRecordView *record)
{
    return *reinterpret_cast<SessionActorFileRecordView **>(
        reinterpret_cast<unsigned char *>(record) + 0x538);
}
int LiveCount()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(owner) + 0x5c);
}
void Reset()
{
    memset(owner, 0, sizeof(*owner));
    memset(dialogue, 0, sizeof(dialogue));
    g_SecondaryDialogueSession = reinterpret_cast<SecondaryDialogueSessionView *>(dialogue);
    ticks = 0;
    for (int i = 0; i < 2; ++i)
    {
        SessionActorRecordEmissionFields &fields = EmissionFields(owner->records + i);
        fields.state = 2;
        fields.metadataScript = 5;
        fields.firstTime.current = 9;
        fields.firstTime.fraction = 9.0f;
        fields.firstTime.scale = &scale;
    }
    // The sentinel outside the 2000-record pass must not be processed.
    owner->records[2000].state532 = 5;
}
void Check(int flags, bool skip, bool paused)
{
    Reset();
    *reinterpret_cast<unsigned int *>(dialogue + 0x60) = flags;
    ChainCallback callback = SessionActorFilesUpdateCallback;
    assert(callback(owner) == 1);
    assert(ticks == (skip || paused ? 0 : 2));
    if (ticks)
        assert(seen[0] == owner->records && seen[1] == owner->records + 1);
    assert(LiveCount() == (skip ? 0 : 2));
    assert(Head(5) == (skip ? 0 : owner->records));
    if (!skip)
    {
        assert(Link(owner->records) == owner->records + 1);
        assert(!Link(owner->records + 1));
    }
    for (int i = 0; i < 2; ++i)
    {
        const SceneVmTimer &time = owner->records[i].firstTime;
        assert(time.current == (skip ? 9 : 10));
        assert(time.fraction == (skip ? 9.0f : 10.0f));
    }
}
}

// Observe only the record tick boundary; the actual pool pass and
// callback are maintained code. The comparison graph also has the tick body.
int __stdcall TickSessionActorRecord(SessionActorFileRecordView *record)
{
    assert(ticks < 2);
    seen[ticks++] = record;
    return 0;
}

int main()
{
    owner = static_cast<SessionActorFilesStorageView *>(calloc(1, sizeof(*owner)));
    assert(owner);
    Check(0, false, false);
    Check(1, true, false);
    Check(4, true, false);
    Check(5, true, false);
    Check(2, false, false);
    Check(0x400, false, false);
    Check(0x402, false, true);
    Check(0x403, true, false);
    Check(0x406, true, false);
    Reset();
    g_SecondaryDialogueSession = NULL;
    assert(SessionActorFilesUpdateCallback(owner) == 1 && ticks == 2 && LiveCount() == 2);
    *reinterpret_cast<unsigned int *>(dialogue + 0x60) = 4;
    g_SecondaryDialogueSession = reinterpret_cast<SecondaryDialogueSessionView *>(dialogue);
    assert(SessionActorFilesUpdateCallback(NULL) == 1);
    free(owner);
    return 0;
}
