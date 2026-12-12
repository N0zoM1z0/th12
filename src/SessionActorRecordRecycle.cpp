#include "SessionActorRecordTick.hpp"
#include "SessionActorFilesLifetime.hpp"

void RecycleSessionActorRecord(SessionActorFileRecordView *record)
{
    record->state532 = 0;
    record->firstTime.SetFrame(-1);
    record->secondTime.SetFrame(-1);
}
