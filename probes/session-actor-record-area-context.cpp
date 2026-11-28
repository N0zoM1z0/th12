#include "SessionActorRecordArea.hpp"
#include "SecondaryActorArea.hpp"
#include "SecondaryCounter.hpp"

// Actual source consumers and a dynamic counter input retain the real lower
// ABI. Diagnostic address anchors remain unexecuted.
extern "C" int __stdcall SessionActorRecordAreaProbe(int kind,
    const CameraVector *center, float radius, int emitItems, int filter,
    SecondaryCounterView *counter, int amount)
{
    switch (kind)
    {
    case 0: return CleanupSessionActorRecordsInCircle(center, radius, emitItems, filter);
    case 1: return MarkSessionActorRecordsInRectangle(emitItems);
    case 2: DamageSecondaryActorsInCircle(center, radius, emitItems); return 0;
    }
    return counter->Subtract(amount);
}
