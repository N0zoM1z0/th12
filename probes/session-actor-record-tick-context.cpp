#include "SessionActorRecordTick.hpp"

// Diagnostic entry with an independent real record input. Missing lower
// control workers may be represented by link anchors; do not run this PE.
extern "C" int __stdcall SessionActorRecordTickProbe(SessionActorFileRecordView *record)
{
    return TickSessionActorRecord(record);
}
